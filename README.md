# 🎮 Tetris Game (C++ / Raylib)

A fully functional **Tetris clone** built in **C++** using the **Raylib** graphics library.  
Developed as part of the **CSE211: Data Structures** course to strengthen understanding of object-oriented design, data structures, and real-time game logic.

---

##  Overview

This project implements the classic Tetris game, focusing on the internal mechanics behind block generation, movement, rotation, collision detection, and scoring.  
The goal was to design the game using fundamental **C++ data structures** (such as `vector` and `map`) and encapsulate behavior through **class-based architecture**.

---

##  Features

- **Grid System:** Custom 2D grid implementation for managing block positions.  
- **Block Architecture:** Each Tetromino type is a subclass of the `Block` base class.  
- **Rotation States:** All block rotations stored using 4×4 grid representations.  
- **Collision Detection:** Functions to ensure blocks remain within bounds and stack correctly.  
- **Row Clearing:** Methods to check for, clear, and shift full rows dynamically.  
- **Hold & Next System:** Allows players to store one block and preview the next.  
- **Difficulty Menu:** Adjustable fall speeds and menu navigation using Raylib UI elements.  
- **Scoring System:** Counts cleared lines and updates dynamically.  
- **Game Over Detection:** Triggered when a new block overlaps with locked cells.  
- **Visual & Audio Elements:** Custom background, colors, and music integration.

---

## Technical Design

- The **grid** is represented as a 2D array where each cell tracks occupancy and color.
- **Block rotation states** are defined in `blocks.cpp` using `std::vector` to hold cell coordinates for all four rotations.
- The **Game class** acts as the main controller:
  - Maintains the current block, next block, and held block.
  - Handles updates, collision checks, and line clearing.
  - Regulates the drop interval for smoother gameplay.
- The **random library** ensures that no Tetromino type repeats until all others have appeared, mimicking modern Tetris behavior.

---

## Technologies Used

- **C++17**
- **Raylib** for graphics and input
- **STL**: `vector`, `map`, and `random`
- **Object-Oriented Programming Principles**

---

## Build & Run

### Prerequisites
- Install [Raylib](https://www.raylib.com/)
- A C++ compiler supporting C++17 (e.g., GCC, MinGW, or Clang)

### Clone and Run
```bash
git clone https://github.com/yourusername/Tetris-CPP.git
cd Tetris-CPP
g++ src/*.cpp -lraylib -o Tetris
./Tetris
