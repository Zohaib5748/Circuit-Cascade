# ⚡ Circuit Cascade

**A C++ Console-Based Puzzle Game | Programming Fundamentals Project | FAST-NUCES**

## 📌 Project Overview

Circuit Cascade is an interactive, console-based puzzle game developed in C++ as part of the Programming Fundamentals course at FAST-NUCES.

The game is played on an **8×8 grid of wire tiles**. The player's objective is to connect a power source to batteries by rotating and swapping tiles. Completing circuits earns points, while consecutive circuits trigger chain reactions called *cascades*, with increasing score multipliers.

The challenge is to achieve the required target score before running out of moves.

## 🎮 Game Features

- **Three Levels:** First Spark, Twin Cells, and Power Grid.
- **8×8 Game Board:** A grid containing different types of wire tiles.
- **Tile Rotation:** Rotate tiles clockwise to create connections.
- **Tile Swapping:** Exchange neighbouring tiles to build a valid path.
- **Power Network Detection:** Identify connected and powered tiles.
- **Circuit Completion:** Connect the source to batteries to score points.
- **Cascade System:** Trigger consecutive circuits with increasing multipliers.
- **Hint System:** Receive suggestions for possible moves.
- **Scoring System:** Earn points based on powered tiles and batteries.
- **Move Management:** Complete each level within its move limit.
- **High Score Table:** Track the best player scores.

## 🛠️ Project Development

The project was developed in three phases according to the Programming Fundamentals project requirements.

### Phase 1 – Planning and Design

Before coding, the game was studied and designed on paper.

This phase included:
- Understanding game mechanics and rules.
- Pseudocode development.
- Flowchart preparation.
- Dry runs and manual testing.
- Planning the program logic.

### Phase 2 – Implementation Without User-Defined Functions

The complete game was implemented using C++ with all game logic inside `main()`.

**Key concepts used:**
- Variables and constants.
- Loops and conditional statements.
- One-dimensional and two-dimensional arrays.
- Character arrays and C-string operations.
- Random number generation.
- Queue-based network searching.
- Input validation.
- Game logic and score management.

This phase focused on implementing the complete game while following the restriction of not using user-defined functions or file handling.

### Phase 3 – Functions and File Handling

The Phase 2 implementation was restructured into a modular C++ program.

**Key improvements:**
- User-defined functions with function prototypes.
- Passing arguments by value and reference.
- Modular program organization.
- Reduced code duplication.
- File handling using `ifstream` and `ofstream`.
- Persistent high-score storage through `highscores.txt`.
- Loading and saving high scores between program sessions.

The objective was to maintain the same gameplay while improving code organization and adding persistent data storage.

## 💻 Technologies and Tools

- **Language:** C++
- **IDE:** Microsoft Visual Studio 2022
- **Compiler:** MSVC
- **Libraries:** iostream, iomanip, cstring, cstdlib, ctime, fstream
- **Version Control:** Git and GitHub

## 🚀 How to Run

1. Clone or download this repository.
2. Open Microsoft Visual Studio 2022.
3. Create or open a C++ Console Project.
4. Add the desired `.cpp` file to the project.
5. Build the solution.
6. Run the program using `Ctrl + F5`.

**Important:** Phase 3 uses `highscores.txt` for persistent high-score storage. Keep the file in the program's working directory.

## 📂 Repository Structure

```text
Circuit-Cascade/
│
├── CircuitCascade.cpp
│   └── Phase 2: Complete implementation inside main()
│
├── CircuitCascade_Functions.cpp
│   └── Phase 3: Modular implementation with file handling
│
└── README.md
    └── Project documentation
```

## 🎯 Learning Outcomes

Working on this project provided practical experience in:

- Translating problem statements into working programs.
- Developing logic for complex programming problems.
- Working with multidimensional arrays.
- Implementing grid-based searching algorithms.
- Understanding functions and modular programming.
- Handling files and persistent data.
- Testing, debugging, and improving program logic.

Special thanks to our Programming Fundamentals instructor for the guidance, support, and practical teaching throughout the project. The project provided a valuable opportunity to apply classroom concepts to a complete programming application.

---

Course: Programming Fundamentals (C++)  
Institution: FAST National University of Computer and Emerging Sciences (FAST-NUCES)  
Project: Circuit Cascade

Built as part of the Programming Fundamentals semester project.
