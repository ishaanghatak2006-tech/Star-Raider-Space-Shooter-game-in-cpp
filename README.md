# Star Raider

[![Language](https://img.shields.io/badge/language-C++-blue.svg)]()
[![Platform](https://img.shields.io/badge/platform-Windows-lightgrey.svg)]()
[![Build](https://img.shields.io/badge/build-g++%20%7C%20MSVC-success.svg)]()

**Star Raider** is a retro-style space shooter built entirely in **C++ for the Windows console**.
The game renders ASCII graphics in real time and uses Windows console APIs to simulate an arcade-style shooting experience directly inside the terminal.

This project demonstrates concepts such as:

* Game loop design
* Collision detection
* Console rendering
* Real-time keyboard input
* Object management with vectors and structs

---

# Gameplay

You control a spaceship positioned at the bottom of the screen.
Falling obstacles descend from the top and must be destroyed before they collide with your ship.

The game progressively becomes harder as the **wave number increases**.

### Enemy Types

| Symbol | Type        | Description       | Points |
| ------ | ----------- | ----------------- | ------ |
| `@`    | Destroyable | Normal obstacle   | +10    |
| `$`    | Armoured    | Requires two hits | +25    |

---

# Controls

| Key   | Action      |
| ----- | ----------- |
| **A** | Move left   |
| **D** | Move right  |
| **W** | Fire bullet |
| **X** | Quit game   |

---

# Game Mechanics

* Player starts with **3 lives**
* Each collision with an obstacle removes one life
* Destroying enemies increases score
* Difficulty scales with score
* Every **100 points increases the wave**

The sidebar displays:

* Score
* Current wave
* Kill count
* Remaining lives

---

# Project Structure

```
Star_Raider/
│
├── Star_Raider.cpp
└── README.md
```

The entire game is implemented in a **single C++ source file**.

---

# Requirements

This project is designed specifically for **Windows** because it uses:

* `windows.h`
* `conio.h`
* Windows console cursor APIs

It will **not compile on Linux or macOS** without modification.

Recommended environment:

* Windows Terminal or PowerShell
* Compiler: **MinGW (g++)** or **MSVC**

---

# Compilation

### Using MinGW (g++)

Open a terminal inside the project directory and run:

```bash
g++ Star_Raider.cpp -o Star_Raider.exe
```

### Using Visual Studio Developer Command Prompt

```bash
cl Star_Raider.cpp
```

---

# Running the Game

After compilation:

```bash
Star_Raider.exe
```

For best results run it inside **Windows Terminal** with a monospaced font such as **Consolas or Cascadia Mono**.

---

# Technical Highlights

Key systems implemented in the game:

* Real-time input using `_kbhit()` and `_getch()`
* 2D grid rendering using `vector<vector<string>>`
* Dynamic object lists using `vector`
* Collision detection between bullets and obstacles
* Basic particle effects for explosions
* Sidebar UI rendered alongside gameplay
* Dynamic difficulty scaling through wave progression

---

# Possible Improvements

Some future ideas for expanding the project:

* Enemy projectiles
* Boss enemies
* Sound effects
* High score persistence
* Cross-platform console support
* Multiple weapon types

---

# Author

Developed as a console game project to explore **real-time terminal rendering and game mechanics in C++**.
