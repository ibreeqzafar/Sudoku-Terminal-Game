<p align="center">
  <img src="docs/hero.svg" alt="Sudoku Terminal - a playable 3D Sudoku board" width="100%">
</p>

<p align="center">
  <img src="https://readme-typing-svg.demolab.com?font=Orbitron&weight=600&size=20&pause=1200&color=FFC53D&center=true&vCenter=true&width=760&lines=Play+Sudoku+in+your+terminal;Three+levels%2C+hints%2C+undo+and+a+timer;Conflicts+glow+red+as+you+play" alt="Typing animation">
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white&labelColor=0B0F1A" alt="C++">
  <img src="https://img.shields.io/badge/Interface-Terminal-FFC53D?style=for-the-badge&labelColor=0B0F1A" alt="Terminal">
  <img src="https://img.shields.io/badge/Levels-Easy%20%7C%20Medium%20%7C%20Hard-FF5F5F?style=for-the-badge&labelColor=0B0F1A" alt="Three levels">
  <img src="https://img.shields.io/badge/Puzzles-Single%20Solution-3DDC84?style=for-the-badge&labelColor=0B0F1A" alt="Every puzzle has one solution">
</p>

<p align="center"><img src="docs/divider.svg" width="100%" alt=""></p>

## 🎮 Watch a game

<p align="center">
  <img src="docs/sudoku-game-demo.gif" alt="Gameplay: the player picks Easy, makes a wrong move that glows red, undoes it, uses check and a hint, then solves the puzzle" width="600">
</p>

<p align="center"><sub>A real game, recorded from the program. <a href="docs/sudoku-game-demo.mp4">Download the video</a></sub></p>

<p align="center"><img src="docs/divider.svg" width="100%" alt=""></p>

## ✨ Features

| | |
|---|---|
| **3 levels** | Easy (40 starting numbers), Medium (32) and Hard (27) |
| **6 built-in puzzles** | Two for each level, picked at random, and each one has exactly one solution |
| **Live mistake spotting** | A number that repeats in its row, column or box turns red, like `[1]` |
| **Hints** | Reveals the answer for one cell |
| **Check** | Marks every wrong number you have entered |
| **Undo** | Takes back your last move, as many times as you like |
| **Timer and score** | Time, moves, hints and mistakes are shown while you play and at the end |
| **Win detection** | The game ends the moment every row, column and box is correct |

## 🕹️ How to play

Fill the board so **every row, every column and every 3×3 box contains 1 to 9 exactly once**. Starting numbers are white and cannot be changed. Your own numbers are gold.

| Type this | What happens |
|---|---|
| `3 5 7` | Puts **7** in **row 3, column 5** |
| `3 5 0` | Clears that cell |
| `h` | Hint: fills in one correct cell |
| `c` | Check: marks your wrong numbers in red |
| `u` | Undo your last move |
| `n` | Start a new puzzle on the same level |
| `q` | Back to the menu |

**What the screen looks like** (the red `[1]` marks show a repeated number)

```text
  Time 00:01   Moves 1   Hints 0   Mistakes 1

       1  2  3   4  5  6   7  8  9
    +---------+---------+---------+
 1  | . [1] 7 |[1] 5  . | 3  .  . |
 2  | 9  .  5 | 3  2  7 | 1  .  . |
 3  | .  .  . | 6  .  . | .  5  . |
    +---------+---------+---------+
 4  | 5  .  3 | .  .  . | 2  7  1 |
 5  | .  7  2 | 5  .  3 | .  8  9 |
 6  | 6  .  8 | .  7  . | 4  .  . |
    +---------+---------+---------+
 7  | .  .  . | 2  .  5 | 9  .  . |
 8  | 1  .  4 | .  9  . | 8  2  . |
 9  | 2  .  9 | 8  .  . | 5  .  7 |
    +---------+---------+---------+

  Careful: that number repeats in its row, column or box.

  Place a number:  row column number   (example: 3 5 7)
  Clear a cell:    row column 0
  Commands:  h hint   c check   u undo   n new   q menu

  Your move >
```

<p align="center"><img src="docs/divider.svg" width="100%" alt=""></p>

## 🚀 Getting started

You need a C++ compiler such as **g++**.

```bash
# 1. Clone the repository
git clone https://github.com/ibreeqzafar/Terminal-Sudoku.git
cd Terminal-Sudoku

# 2. Compile the game
g++ -std=c++11 SudokuGame.cpp -o sudoku

# 3. Play
./sudoku          # on Windows: sudoku.exe
```

> **Tip:** use a terminal that supports colours (Windows Terminal, the VS Code terminal, or any Linux or macOS terminal). If colours look broken, open the file and change `const bool FANCY = true;` to `false` for plain text.

<details>
<summary><b>🗂️ Project structure</b></summary>

```text
Terminal-Sudoku/
├── SudokuGame.cpp        # the playable game
├── SudokuChecker.cpp     # the original program: checks whether a board is correct
├── README.md
└── docs/                 # images and demo videos used in this README
```

</details>

<details>
<summary><b>🧠 How the game works</b></summary>

<br>

- The board lives in 2D arrays: `board` (what you see), `puzzle` (the starting numbers) and `solution` (the answer).
- A move is typed as three numbers and checked before it is placed. Starting numbers cannot be overwritten.
- `isConflict()` looks along the row, column and 3×3 box to find repeats, which is what turns a cell red.
- Every move is saved in an undo list, so `u` can bring the old value back.
- The game is won when no cell is empty and the same three checks used in `SudokuChecker.cpp` all pass.

</details>

<p align="center"><img src="docs/divider.svg" width="100%" alt=""></p>

## ✅ Bonus: Sudoku Checker

This repository also contains the first version of the project, **`SudokuChecker.cpp`**. It takes ready-made boards and reports whether each one is correct.

<p align="center">
  <img src="docs/sudoku-demo.gif" alt="Sudoku Checker demo: it draws a board and shows PASS or FAIL for rows, columns and 3x3 boxes" width="520">
</p>

<details>
<summary><b>How the checker works</b></summary>

<br>

<p align="center">
  <img src="docs/how-it-checks.svg" alt="The three checks: one row, one column and one 3x3 box are highlighted on a 9x9 board" width="100%">
</p>

For every row, column and box, it counts how many times each number from 1 to 9 appears. A correct Sudoku has each number exactly once.

**A correct board**

```text
  BOARD 1 of 3  -  Classic puzzle

       1  2  3   4  5  6   7  8  9
    +---------+---------+---------+
 1  | 5  3  4 | 6  7  8 | 9  1  2 |
 2  | 6  7  2 | 1  9  5 | 3  4  8 |
 3  | 1  9  8 | 3  4  2 | 5  6  7 |
    +---------+---------+---------+
 4  | 8  5  9 | 7  6  1 | 4  2  3 |
 5  | 4  2  6 | 8  5  3 | 7  9  1 |
 6  | 7  1  3 | 9  2  4 | 8  5  6 |
    +---------+---------+---------+
 7  | 9  6  1 | 5  3  7 | 2  8  4 |
 8  | 2  8  7 | 4  1  9 | 6  3  5 |
 9  | 3  4  5 | 2  8  6 | 1  7  9 |
    +---------+---------+---------+

  Rows       [ PASS ]
  Columns    [ PASS ]
  3x3 Boxes  [ PASS ]
```

**A board with mistakes**

```text
  BOARD 3 of 3  -  Random board

       1  2  3   4  5  6   7  8  9
    +---------+---------+---------+
 1  | 8  7  2 | 1  9  3 |[3] 9  5 |
 2  | 7  7  9 | 1  3  8 | 1  3  4 |
 3  | 8  2  2 | 5  4  2 | 4  7  6 |
    +---------+---------+---------+
 4  | 4  8  5 | 3  6  2 | 2  4  1 |
 5  | 2  6  8 | 4  4  5 | 3  2  6 |
 6  | 9  2  8 | 3  9  7 | 2  5  1 |
    +---------+---------+---------+
 7  | 4  6  8 | 9  7  4 | 2  9  7 |
 8  | 4  8  1 | 2  7  4 | 9  2  5 |
 9  | 3  2  6 | 6  1  6 | 4  1  5 |
    +---------+---------+---------+

  Rows       [ FAIL ]  repeated number at row 1, column 7
  Columns    [ FAIL ]  repeated number at row 7, column 1
  3x3 Boxes  [ FAIL ]  repeated number at row 3, column 2
```

Compile it with `g++ -std=c++11 SudokuChecker.cpp -o checker` and run `./checker`.

</details>

<p align="center"><img src="docs/divider.svg" width="100%" alt=""></p>

## 🔮 Roadmap

- [ ] Generate a brand-new puzzle every game
- [ ] Pencil marks (small notes in a cell)
- [ ] Save and load a game
- [ ] A best-times scoreboard

## 👩‍💻 Author

**Umamah Ibreeq Zafar**, Software Engineering, UBIT, University of Karachi
Started as an *Introduction to Programming* assignment and grew into a full game.

[LinkedIn](https://www.linkedin.com/in/umamah-ibreeq-9a2bb63a8/) · [GitHub](https://github.com/ibreeqzafar)

<p align="center"><b>⭐ If you liked this project, consider giving it a star ⭐</b></p>

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:FFC53D,100:3B5BFF&height=110&section=footer" width="100%" alt="">
