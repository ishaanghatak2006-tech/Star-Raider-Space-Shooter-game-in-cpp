#include <bits/stdc++.h>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include <numeric>
#include <array>
using namespace std;

#define ROW     28
#define COL     40
#define SIDEBAR 20   // width of the right-side info panel

#define C_RESET   "\033[0m"
#define C_RED     "\033[31m"
#define C_GREEN   "\033[32m"
#define C_YELLOW  "\033[33m"
#define C_BLUE    "\033[34m"
#define C_MAGENTA "\033[35m"
#define C_CYAN    "\033[36m"
#define C_WHITE   "\033[37m"
#define C_BOLD    "\033[1m"
#define C_DIM     "\033[2m"

//globlas
int  score     = 0;
int  lives     = 3;
int  wave      = 1;
int  killCount = 0;
bool gameover  = false;

struct Cart { int x, y; };

struct Obstacle {
    int x, y;
    string shape;
    bool active;
    bool tough;   // true = takes 2 hits
    int  hp;
};

struct Bullet {
    int x, y;
    string shape;
    bool alive;
    bool isEnemy;
};

struct Particle {
    int x, y;
    int life;
    string glyph;
};

Cart ship[4];

void hideCursor();
void gotoxy(int x, int y);
void setColor(const string& code);
void drawBorder();
void drawSidebar();
void drawTitleScreen();
void drawGameOver();
void frame(vector<vector<string>>& v);
void printFrame(vector<vector<string>>& v);
void shipBody(vector<vector<string>>& v);
void updatePos(int dy);
void handleInput(vector<vector<string>>& v, vector<Bullet>& bullets);
void spawnObstacle(vector<vector<string>>& v, vector<Obstacle>& obs);
void moveObstacles(vector<vector<string>>& v, vector<Obstacle>& obs);
void spawnBullet(vector<vector<string>>& v, vector<Bullet>& bullets);
void moveBullets(vector<vector<string>>& v, vector<Bullet>& bullets);
void checkCollisions(vector<vector<string>>& v, vector<Bullet>& bullets, vector<Obstacle>& obs, vector<Particle>& sparks);
void updateParticles(vector<vector<string>>& v, vector<Particle>& sparks);
void checkShipCollision(vector<Obstacle>& obs);


void hideCursor() {
    CONSOLE_CURSOR_INFO ci;
    ci.bVisible = FALSE;
    ci.dwSize   = 1;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci);
}

void gotoxy(int x, int y) {
    COORD c = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void frame(vector<vector<string>>& v) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (j == 0 || j == COL - 1)
                v[i][j] = C_DIM "|" C_RESET;
            else
                v[i][j] = " ";
        }
    }
}

void printFrame(vector<vector<string>>& v) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++)
            cout << v[i][j];
        cout << "\n";
    }
}

void drawBorder() {
    // top bar
    gotoxy(0, 0);
    cout << C_CYAN C_BOLD;
    cout << "╔";
    for (int i = 0; i < COL - 2; i++) cout << "═";
    cout << "╦";
    for (int i = 0; i < SIDEBAR - 2; i++) cout << "═";
    cout << "╗" C_RESET;

    // bottom bar
    gotoxy(0, ROW + 1);
    cout << C_CYAN C_BOLD;
    cout << "╚";
    for (int i = 0; i < COL - 2; i++) cout << "═";
    cout << "╩";
    for (int i = 0; i < SIDEBAR - 2; i++) cout << "═";
    cout << "╝" C_RESET;

    // side verticals
    for (int r = 1; r <= ROW; r++) {
        gotoxy(0, r);
        cout << C_CYAN C_BOLD "║" C_RESET;
        gotoxy(COL - 1, r);
        cout << C_CYAN C_BOLD "║" C_RESET;
        gotoxy(COL + SIDEBAR - 1, r);
        cout << C_CYAN C_BOLD "║" C_RESET;
    }
}

void drawSidebar() {
    int sx = COL + 1;   // start column for sidebar text

    //title
    gotoxy(sx, 1);
    cout << C_CYAN C_BOLD " ★  STAR RAIDER  ★" C_RESET;
    gotoxy(sx, 2);
    cout << C_DIM " ─────────────────" C_RESET;

    //score
    gotoxy(sx, 4);
    cout << C_YELLOW C_BOLD " SCORE" C_RESET;
    gotoxy(sx, 5);
    cout << C_WHITE "  " << setw(8) << score << C_RESET;

    // wave
    gotoxy(sx, 7);
    cout << C_MAGENTA C_BOLD " WAVE" C_RESET;
    gotoxy(sx, 8);
    cout << C_WHITE "  " << setw(8) << wave << C_RESET;

    //kills
    gotoxy(sx, 10);
    cout << C_GREEN C_BOLD " KILLS" C_RESET;
    gotoxy(sx, 11);
    cout << C_WHITE "  " << setw(8) << killCount << C_RESET;

    //lives
    gotoxy(sx, 13);
    cout << C_RED C_BOLD " LIVES" C_RESET;
    gotoxy(sx, 14);
    cout << " ";
    for (int i = 0; i < lives; i++)   cout << C_RED "♥ " C_RESET;
    for (int i = lives; i < 3; i++)   cout << C_DIM "♡ " C_RESET;
    cout << "   ";  // clear old icons if lives drop

    //divider
    gotoxy(sx, 16);
    cout << C_DIM " ─────────────────" C_RESET;

    //controls
    gotoxy(sx, 17);
    cout << C_CYAN " CONTROLS" C_RESET;
    gotoxy(sx, 18);
    cout << C_DIM "  A / D  move" C_RESET;
    gotoxy(sx, 19);
    cout << C_DIM "  W      shoot" C_RESET;
    gotoxy(sx, 20);
    cout << C_DIM "  X      quit" C_RESET;

    // obstacles legend
    gotoxy(sx, 22);
    cout << C_DIM " ─────────────────" C_RESET;
    gotoxy(sx, 23);
    cout << C_GREEN "  @" C_RESET C_DIM "  destroyable" C_RESET;
    gotoxy(sx, 24);
    cout << C_BLUE "  $" C_RESET C_DIM "  armoured (2hp)" C_RESET;
}

void drawTitleScreen() {
    system("cls");
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, FOREGROUND_GREEN | FOREGROUND_INTENSITY);

    cout << "\n\n";
    cout << "     ╔══════════════════════════════════════╗\n";
    cout << "     ║                                      ║\n";
    cout << "     ║    ★  S T A R   R A I D E R  ★      ║\n";
    cout << "     ║        Retro Space Shooter           ║\n";
    cout << "     ║                                      ║\n";
    cout << "     ║   [ A ] move left                    ║\n";
    cout << "     ║   [ D ] move right                   ║\n";
    cout << "     ║   [ W ] fire                         ║\n";
    cout << "     ║   [ X ] quit                         ║\n";
    cout << "     ║                                      ║\n";
    cout << "     ║    @ = destroyable  (+10 pts)        ║\n";
    cout << "     ║    $ = armoured     (+25 pts)        ║\n";
    cout << "     ║                                      ║\n";
    cout << "     ║      Press ENTER to launch...        ║\n";
    cout << "     ║                                      ║\n";
    cout << "     ╚══════════════════════════════════════╝\n\n";

    SetConsoleTextAttribute(h, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);

    // wait for enter
    while (true) {
        if (_kbhit()) {
            char c = _getch();
            if (c == '\r' || c == '\n') break;
        }
        Sleep(50);
    }
}

void drawGameOver() {
    system("cls");
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, FOREGROUND_RED | FOREGROUND_INTENSITY);

    cout << "\n\n";
    cout << "     ╔══════════════════════════════════════╗\n";
    cout << "     ║                                      ║\n";
    cout << "     ║         G A M E   O V E R            ║\n";
    cout << "     ║                                      ║\n";

    SetConsoleTextAttribute(h, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    cout << "     ║   Final Score : " << setw(8) << score << "              ║\n";
    cout << "     ║   Wave reached: " << setw(8) << wave  << "              ║\n";
    cout << "     ║   Total kills : " << setw(8) << killCount << "              ║\n";
    cout << "     ║                                      ║\n";

    SetConsoleTextAttribute(h, FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    cout << "     ╚══════════════════════════════════════╝\n\n";

    SetConsoleTextAttribute(h, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}

void shipBody(vector<vector<string>>& v) {
    // ship sprite: nose / body / fins
    string sprite[4] = {
        C_YELLOW "▲" C_RESET,
        C_RED    "█" C_RESET,
        C_RED    "█" C_RESET,
        C_CYAN   "╨" C_RESET
    };
    for (int i = 0; i < 4; i++)
        v[ship[i].x][ship[i].y] = sprite[i];
}

void updatePos(int dy) {
    for (int i = 0; i < 4; i++)
        ship[i].y += dy;
}

void handleInput(vector<vector<string>>& v, vector<Bullet>& bullets) {
    while (_kbhit()) {
        char key = _getch();
        switch (key) {
            case 'a': case 'A':
                if (ship[0].y > 2) updatePos(-1);
                break;
            case 'd': case 'D':
                if (ship[0].y < COL - 2) updatePos(1);
                break;
            case 'w': case 'W':
                spawnBullet(v, bullets);
                break;
            case 'x': case 'X':
                gameover = true;
                break;
            default: break;
        }
    }
}

void spawnBullet(vector<vector<string>>& v, vector<Bullet>& bullets) {
    int bx = ship[0].x - 1;
    int by = ship[0].y;
    if (bx >= 1)
        bullets.push_back({ bx, by, C_YELLOW "|" C_RESET, true, false });
}

void moveBullets(vector<vector<string>>& v, vector<Bullet>& bullets) {
    for (Bullet& b : bullets) {
        if (!b.alive) continue;
        v[b.x][b.y] = " ";
        b.x--;
        if (b.x <= 0) {
            b.alive = false;
        } else {
            v[b.x][b.y] = b.shape;
        }
    }
    bullets.erase(remove_if(bullets.begin(), bullets.end(),
        [](const Bullet& b) { return !b.alive; }), bullets.end());
}

void spawnObstacle(vector<vector<string>>& v, vector<Obstacle>& obs) {
    // spawn rate increases with wave
    int chance = max(5, 20 - wave * 2);
    if (rand() % chance != 0) return;

    bool tough = (rand() % 3 == 0);   // 1-in-3 chance of armoured
    string sh  = tough
        ? (C_BLUE "$" C_RESET)
        : (C_GREEN "@" C_RESET);

    array<int, COL - 2> arr;
    iota(arr.begin(), arr.end(), 1);
    int col_idx = arr[rand() % (COL - 2)];

    obs.push_back({ 0, col_idx, sh, true, tough, tough ? 2 : 1 });
    v[obs.back().x][obs.back().y] = obs.back().shape;
}

void moveObstacles(vector<vector<string>>& v, vector<Obstacle>& obs) {
    for (Obstacle& o : obs) {
        if (!o.active) continue;
        v[o.x][o.y] = " ";
        if (o.x >= ROW - 1) {
            o.active = false;
        } else {
            o.x++;
            v[o.x][o.y] = o.shape;
        }
    }
    obs.erase(remove_if(obs.begin(), obs.end(),
        [](const Obstacle& o) { return !o.active; }), obs.end());
}

void checkCollisions(vector<vector<string>>& v, vector<Bullet>& bullets,
                     vector<Obstacle>& obs, vector<Particle>& sparks) {
    for (Bullet& b : bullets) {
        if (!b.alive) continue;
        for (Obstacle& o : obs) {
            if (!o.active) continue;
            if (b.x == o.x && b.y == o.y) {
                o.hp--;
                b.alive = false;
                v[b.x][b.y] = " ";
                if (o.hp <= 0) {
                    o.active = false;
                    v[o.x][o.y] = " ";
                    score     += o.tough ? 25 : 10;
                    killCount++;
                    // spawn a little explosion
                    sparks.push_back({ o.x, o.y, 4, C_YELLOW "*" C_RESET });
                } else {
                    // show damage on armoured block
                    o.shape = C_MAGENTA "%" C_RESET;
                    v[o.x][o.y] = o.shape;
                }
                break;
            }
        }
    }
    // wave counter
    wave = 1 + score / 100;
}

void checkShipCollision(vector<Obstacle>& obs) {
    for (Obstacle& o : obs) {
        if (!o.active) continue;
        for (int i = 0; i < 4; i++) {
            if (o.x == ship[i].x && o.y == ship[i].y) {
                o.active = false;
                lives--;
                if (lives <= 0) gameover = true;
                return;
            }
        }
    }
}

void updateParticles(vector<vector<string>>& v, vector<Particle>& sparks) {
    for (Particle& p : sparks) {
        if (p.life <= 0) {
            v[p.x][p.y] = " ";
            continue;
        }
        v[p.x][p.y] = p.glyph;
        p.life--;
    }
    sparks.erase(remove_if(sparks.begin(), sparks.end(),
        [](const Particle& p) { return p.life <= 0; }), sparks.end());
}


int main() {
    SetConsoleOutputCP(CP_UTF8);
    srand((unsigned)time(0));
    hideCursor();

    drawTitleScreen();
    system("cls");


    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    SMALL_RECT windowSize = { 0, 0, (SHORT)(COL + SIDEBAR), (SHORT)(ROW + 2) };
    SetConsoleWindowInfo(hOut, TRUE, &windowSize);
    COORD bufSize = { (SHORT)(COL + SIDEBAR + 2), (SHORT)(ROW + 4) };
    SetConsoleScreenBufferSize(hOut, bufSize);

    vector<vector<string>> v(ROW, vector<string>(COL));
    vector<Obstacle>  obs;
    vector<Bullet>    bullets;
    vector<Particle>  sparks;

    int midCol = COL / 2;
    ship[0] = { ROW - 6, midCol };
    ship[1] = { ROW - 5, midCol };
    ship[2] = { ROW - 4, midCol };
    ship[3] = { ROW - 3, midCol };

    // first full draw
    drawBorder();
    frame(v);
    shipBody(v);
    gotoxy(1, 1);
    printFrame(v);
    drawSidebar();

    int frameCount = 0;

    while (!gameover) {
        gotoxy(1, 1);
        frame(v);
        handleInput(v, bullets);
        checkCollisions(v, bullets, obs, sparks);
        moveBullets(v, bullets);
        moveObstacles(v, obs);
        checkShipCollision(obs);
        spawnObstacle(v, obs);
        updateParticles(v, sparks);
        shipBody(v);
        printFrame(v);
        drawSidebar();

        frameCount++;
        Sleep(45);
    }

    drawGameOver();
    return 0;
}