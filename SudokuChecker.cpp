// ============================================================
//  SUDOKU CHECKER
//  Checks whether a 9x9 Sudoku board is correct by verifying
//  every row, every column and every 3x3 box.
//  Author: Umamah Ibreeq Zafar
// ============================================================
#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;

// ---------- display settings ----------
// true  = coloured, game-style screen (needs a terminal that supports ANSI colours)
// false = plain text, no colours and no screen clearing
const bool FANCY = true;

const char* RESET = FANCY ? "\033[0m"  : "";
const char* BOLD  = FANCY ? "\033[1m"  : "";
const char* RED   = FANCY ? "\033[31m" : "";
const char* GREEN = FANCY ? "\033[32m" : "";
const char* GOLD  = FANCY ? "\033[33m" : "";
const char* CYAN  = FANCY ? "\033[36m" : "";
const char* GRAY  = FANCY ? "\033[90m" : "";

// ---------- the three checks ----------
// Each check returns true if the board is fine. If it finds a repeated number,
// it returns false and stores the position of the repeat in errRow / errCol.
bool checkRows(int sudoku[9][9], int &errRow, int &errCol);
bool checkColumns(int sudoku[9][9], int &errRow, int &errCol);
bool checkBoxes(int sudoku[9][9], int &errRow, int &errCol); // boxes = the nine 3 by 3 squares

// ---------- screen helpers ----------
void clearScreen();
void printBanner();
void printBoard(int sudoku[9][9], int errRow, int errCol);
void printCheck(const char* name, bool ok, int errRow, int errCol);
bool checkBoard(int sudoku[9][9], const char* title);
void waitForEnter();

int main() {
    system(""); // lets colours work in the Windows terminal (harmless elsewhere)

    int sudoku1[9][9] = {{5,3,4,6,7,8,9,1,2},
                         {6,7,2,1,9,5,3,4,8},
                         {1,9,8,3,4,2,5,6,7},
                         {8,5,9,7,6,1,4,2,3},
                         {4,2,6,8,5,3,7,9,1},
                         {7,1,3,9,2,4,8,5,6},
                         {9,6,1,5,3,7,2,8,4},
                         {2,8,7,4,1,9,6,3,5},
                         {3,4,5,2,8,6,1,7,9}};

    int sudoku2[9][9] = {{8,2,7,1,5,4,3,9,6},
                         {9,6,5,3,2,7,1,4,8},
                         {3,4,1,6,8,9,7,5,2},
                         {5,9,3,4,6,8,2,7,1},
                         {4,7,2,5,1,3,6,8,9},
                         {6,1,8,9,7,2,4,3,5},
                         {7,8,6,2,3,5,9,1,4},
                         {1,5,4,7,9,6,8,2,3},
                         {2,3,9,8,4,1,5,6,7}};

    int sudoku3[9][9];
    srand(time(0));
    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++)
            sudoku3[r][c] = rand() % 9 + 1; // random number from 1 to 9

    int valid = 0;

    clearScreen();
    printBanner();
    if (checkBoard(sudoku1, "BOARD 1 of 3  -  Classic puzzle")) valid++;
    waitForEnter();

    clearScreen();
    printBanner();
    if (checkBoard(sudoku2, "BOARD 2 of 3  -  Second puzzle")) valid++;
    waitForEnter();

    clearScreen();
    printBanner();
    if (checkBoard(sudoku3, "BOARD 3 of 3  -  Random board")) valid++;

    cout << "\n  " << GOLD << BOLD << "SCOREBOARD" << RESET << "\n";
    cout << "  Boards checked : 3\n";
    cout << "  Valid boards   : " << GREEN << valid << RESET << "\n";
    cout << "  Invalid boards : " << RED << 3 - valid << RESET << "\n\n";
    return 0;
}

// ============================================================
//  THE CHECKS
// ============================================================
bool checkRows(int sudoku[9][9], int &errRow, int &errCol) {
    // go through every row, and count how many times each number 1-9 appears
    for (int row = 0; row < 9; row++) {
        for (int num = 1; num <= 9; num++) {
            int count = 0;
            for (int col = 0; col < 9; col++) {
                if (num == sudoku[row][col]) {
                    count++;            // a correct row has every number exactly once
                    if (count > 1) {    // seen twice = repeated number
                        errRow = row;
                        errCol = col;
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

bool checkColumns(int sudoku[9][9], int &errRow, int &errCol) {
    // same idea, but we walk down each column instead
    for (int col = 0; col < 9; col++) {
        for (int num = 1; num <= 9; num++) {
            int count = 0;
            for (int row = 0; row < 9; row++) {
                if (num == sudoku[row][col]) {
                    count++;
                    if (count > 1) {
                        errRow = row;
                        errCol = col;
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

bool checkBoxes(int sudoku[9][9], int &errRow, int &errCol) {
    // the board has nine 3x3 boxes; (boxRow, boxCol) is the top-left corner of each one
    for (int boxRow = 0; boxRow < 9; boxRow += 3) {
        for (int boxCol = 0; boxCol < 9; boxCol += 3) {
            for (int num = 1; num <= 9; num++) {
                int count = 0;
                for (int i = 0; i < 3; i++) {
                    for (int j = 0; j < 3; j++) {
                        if (num == sudoku[boxRow + i][boxCol + j]) {
                            count++;
                            if (count > 1) {
                                errRow = boxRow + i;
                                errCol = boxCol + j;
                                return false;
                            }
                        }
                    }
                }
            }
        }
    }
    return true;
}

// ============================================================
//  SCREEN HELPERS
// ============================================================
void clearScreen() {
    if (FANCY) cout << "\033[2J\033[H";
}

void printBanner() {
    cout << "\n";
    cout << "  " << CYAN << "=================================" << RESET << "\n";
    cout << "  " << GOLD << BOLD << "         SUDOKU  CHECKER" << RESET << "\n";
    cout << "  " << CYAN << "=================================" << RESET << "\n";
}

void printBoard(int sudoku[9][9], int errRow, int errCol) {
    const char* border = "    +---------+---------+---------+";

    cout << GRAY << "       1  2  3   4  5  6   7  8  9" << RESET << "\n";
    for (int r = 0; r < 9; r++) {
        if (r % 3 == 0) cout << CYAN << border << RESET << "\n";
        cout << GRAY << " " << r + 1 << "  " << RESET << CYAN << "|" << RESET;
        for (int c = 0; c < 9; c++) {
            if (r == errRow && c == errCol)
                cout << RED << BOLD << "[" << sudoku[r][c] << "]" << RESET; // the repeated number
            else
                cout << " " << sudoku[r][c] << " ";
            if (c % 3 == 2) cout << CYAN << "|" << RESET;
        }
        cout << "\n";
    }
    cout << CYAN << border << RESET << "\n";
}

void printCheck(const char* name, bool ok, int errRow, int errCol) {
    cout << "  " << name << "  ";
    if (ok) {
        cout << GREEN << BOLD << "[ PASS ]" << RESET << "\n";
    } else {
        cout << RED << BOLD << "[ FAIL ]" << RESET
             << "  repeated number at row " << errRow + 1
             << ", column " << errCol + 1 << "\n";
    }
}

// Prints the board, runs all three checks and shows the result.
// Returns true if the board is a correct Sudoku.
bool checkBoard(int sudoku[9][9], const char* title) {
    int rowR = -1, rowC = -1, colR = -1, colC = -1, boxR = -1, boxC = -1;

    bool rowsOK  = checkRows(sudoku, rowR, rowC);
    bool colsOK  = checkColumns(sudoku, colR, colC);
    bool boxesOK = checkBoxes(sudoku, boxR, boxC);

    // highlight the first repeated number we found on the board
    int markRow = -1, markCol = -1;
    if (!rowsOK)       { markRow = rowR; markCol = rowC; }
    else if (!colsOK)  { markRow = colR; markCol = colC; }
    else if (!boxesOK) { markRow = boxR; markCol = boxC; }

    cout << "\n  " << BOLD << title << RESET << "\n\n";
    printBoard(sudoku, markRow, markCol);

    cout << "\n";
    printCheck("Rows     ", rowsOK, rowR, rowC);
    printCheck("Columns  ", colsOK, colR, colC);
    printCheck("3x3 Boxes", boxesOK, boxR, boxC);
    cout << "\n";

    bool correct = rowsOK && colsOK && boxesOK;
    if (correct)
        cout << "  " << GREEN << BOLD << "SOLVED!  This Sudoku is correct." << RESET << "\n";
    else
        cout << "  " << RED << BOLD << "NOT VALID.  This Sudoku is incorrect." << RESET << "\n";
    return correct;
}

void waitForEnter() {
    cout << "\n  " << GRAY << "Press ENTER for the next board..." << RESET;
    cin.get();
}
