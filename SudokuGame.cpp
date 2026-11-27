// ============================================================
//  SUDOKU  -  a game you play in the terminal
//  Fill the 9x9 board so every row, every column and every
//  3x3 box contains the numbers 1 to 9 exactly once.
//  Author: Umamah Ibreeq Zafar
// ============================================================
#include <iostream>
#include <string>
#include <sstream>
#include <cctype>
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

// ---------- the puzzles ----------
// Each puzzle is 81 characters, read row by row. 0 means an empty cell.
// There are two puzzles for each level: EASY, MEDIUM and HARD.
// Every puzzle has exactly one solution.
const char* PUZZLES[3][2] = {
    {"500078900602100008000002067850760400020053001013000006061537084207019005300280109",
     "007150300905327100000600050503000271072503089608070400000205900104090820209800507"},
    {"400800102007004065001009000604000007520000800700605910000950020052081679000030000",
     "005100074070200300000050800000005006852940730716030005040080000060000400981020060"},
    {"100009005200000000070050361067010002000900050032006904000460180004001006000000000",
     "200670401000052070706000000800540000003206000001000004070000009008461300060800000"}
};

const char* SOLUTIONS[3][2] = {
    {"534678912672195348198342567859761423426853791713924856961537284287419635345286179",
     "827154396965327148341689752593468271472513689618972435786235914154796823239841567"},
    {"465873192897214365231569748614398257529147836783625914178956423352481679946732581",
     "325198674178264359694357812439715286852946731716832945547689123263571498981423567"},
    {"183649725256137498479258361967514832841923657532786914795462183324891576618375249",
     "235678491489152673716934582827543916943216758651789234174325869598461327362897145"}
};

const char* LEVEL_NAMES[3] = {"EASY", "MEDIUM", "HARD"};

// ---------- game data ----------
int board[9][9];        // what the player sees right now
int puzzle[9][9];       // the starting numbers (0 = empty). These cannot be changed.
int solution[9][9];     // the correct answer
bool wrongMark[9][9];   // cells flagged by the "check" command

int undoRow[1000], undoCol[1000], undoOld[1000];  // history for the "undo" command
int undoCount = 0;

int moves = 0, hints = 0, mistakes = 0;
time_t startTime;
string message = "";    // the line of feedback shown under the board

// ---------- function list ----------
bool checkRows(int sudoku[9][9], int &errRow, int &errCol);
bool checkColumns(int sudoku[9][9], int &errRow, int &errCol);
bool checkBoxes(int sudoku[9][9], int &errRow, int &errCol);
bool isSolved();
bool isConflict(int r, int c);
void loadPuzzle(int level);
void clearScreen();
void printBanner(const string &title);
void drawGame(int level);
void placeNumber(int r, int c, int n);
void giveHint();
void checkEntries();
void undoMove();
void showWinScreen(int level);
int  playGame(int level);

int main() {
    system(""); // lets colours work in the Windows terminal (harmless elsewhere)

    // SUDOKU_SEED is only for testing. Normally the puzzle is picked at random.
    const char* seedText = getenv("SUDOKU_SEED");
    srand(seedText ? atoi(seedText) : (unsigned)time(0));

    while (true) {
        clearScreen();
        printBanner("S U D O K U");
        cout << "\n  Choose a level:\n\n";
        cout << "    " << GREEN << "1" << RESET << "  Easy\n";
        cout << "    " << GOLD  << "2" << RESET << "  Medium\n";
        cout << "    " << RED   << "3" << RESET << "  Hard\n";
        cout << "    " << GRAY  << "q" << RESET << "  Quit\n\n";
        cout << "  " << GRAY << "Goal: put 1-9 in every row, column and 3x3 box,\n"
             << "  with no number repeated." << RESET << "\n\n";
        cout << "  Your choice > ";

        string line;
        if (!getline(cin, line)) break;
        char choice = line.empty() ? ' ' : (char)tolower(line[0]);

        if (choice >= '1' && choice <= '3') playGame(choice - '1');
        else if (choice == 'q') break;
    }

    cout << "\n  Thanks for playing!\n\n";
    return 0;
}

// ============================================================
//  THE GAME LOOP
// ============================================================
// Returns 1 if the player solved the puzzle, 0 if they went back to the menu.
int playGame(int level) {
    loadPuzzle(level);

    while (true) {
        drawGame(level);

        string line;
        if (!getline(cin, line)) return 0;

        message = "";
        int r, c, n;
        istringstream numbers(line);

        if (numbers >> r >> c >> n) {
            // the player typed three numbers: row, column and the number to place
            placeNumber(r, c, n);
            if (isSolved()) {
                showWinScreen(level);
                return 1;
            }
        } else {
            // otherwise it should be a one-letter command
            char cmd = ' ';
            istringstream word(line);
            word >> cmd;
            cmd = (char)tolower(cmd);

            if (cmd == 'h') giveHint();
            else if (cmd == 'c') checkEntries();
            else if (cmd == 'u') undoMove();
            else if (cmd == 'n') loadPuzzle(level);
            else if (cmd == 'q') return 0;
            else message = "I did not understand that. Type: row column number (like 3 5 7).";

            if (isSolved()) {
                showWinScreen(level);
                return 1;
            }
        }
    }
}

// Picks one of the two puzzles of this level and resets the score.
void loadPuzzle(int level) {
    int pick = rand() % 2;
    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++) {
            puzzle[r][c]   = PUZZLES[level][pick][r * 9 + c] - '0';
            solution[r][c] = SOLUTIONS[level][pick][r * 9 + c] - '0';
            board[r][c]    = puzzle[r][c];
            wrongMark[r][c] = false;
        }
    }
    undoCount = 0;
    moves = hints = mistakes = 0;
    startTime = time(0);
    message = "Good luck!";
}

// ============================================================
//  PLAYER ACTIONS
// ============================================================
void placeNumber(int r, int c, int n) {
    if (r < 1 || r > 9 || c < 1 || c > 9 || n < 0 || n > 9) {
        message = "Row and column must be 1-9, and the number 0-9 (0 clears a cell).";
        return;
    }
    r--; c--;   // the player counts from 1, the array counts from 0

    if (puzzle[r][c] != 0) {
        message = "That is a starting number. It cannot be changed.";
        return;
    }
    if (board[r][c] == n) {
        message = "That cell already has that number.";
        return;
    }

    // remember the old value so "undo" can bring it back
    undoRow[undoCount] = r;
    undoCol[undoCount] = c;
    undoOld[undoCount] = board[r][c];
    undoCount++;

    board[r][c] = n;
    moves++;
    for (int i = 0; i < 9; i++)
        for (int j = 0; j < 9; j++) wrongMark[i][j] = false;

    if (n == 0) {
        message = "Cell cleared.";
        return;
    }
    if (n != solution[r][c]) mistakes++;

    if (isConflict(r, c)) message = "Careful: that number repeats in its row, column or box.";
    else message = "Placed " + to_string(n) + " at row " + to_string(r + 1) + ", column " + to_string(c + 1) + ".";
}

void giveHint() {
    // collect every cell that is empty or wrong, then reveal one of them
    int hr[81], hc[81], count = 0;
    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++)
            if (puzzle[r][c] == 0 && board[r][c] != solution[r][c]) {
                hr[count] = r;
                hc[count] = c;
                count++;
            }

    if (count == 0) {
        message = "Nothing to hint: every cell already matches the answer.";
        return;
    }
    int pick = rand() % count;
    int r = hr[pick], c = hc[pick];

    undoRow[undoCount] = r;
    undoCol[undoCount] = c;
    undoOld[undoCount] = board[r][c];
    undoCount++;

    board[r][c] = solution[r][c];
    hints++;
    message = "Hint: row " + to_string(r + 1) + ", column " + to_string(c + 1) +
              " is " + to_string(solution[r][c]) + ".";
}

void checkEntries() {
    int wrong = 0;
    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++) {
            wrongMark[r][c] = (puzzle[r][c] == 0 && board[r][c] != 0 && board[r][c] != solution[r][c]);
            if (wrongMark[r][c]) wrong++;
        }

    if (wrong == 0) message = "Everything you have entered so far is correct!";
    else message = to_string(wrong) + " wrong number(s) are marked in red.";
}

void undoMove() {
    if (undoCount == 0) {
        message = "Nothing to undo.";
        return;
    }
    undoCount--;
    board[undoRow[undoCount]][undoCol[undoCount]] = undoOld[undoCount];
    for (int i = 0; i < 9; i++)
        for (int j = 0; j < 9; j++) wrongMark[i][j] = false;
    message = "Last move undone.";
}

// ============================================================
//  CHECKING THE BOARD (the same idea as SudokuChecker.cpp)
// ============================================================
bool checkRows(int sudoku[9][9], int &errRow, int &errCol) {
    for (int row = 0; row < 9; row++) {
        for (int num = 1; num <= 9; num++) {
            int count = 0;
            for (int col = 0; col < 9; col++) {
                if (num == sudoku[row][col]) {
                    count++;
                    if (count > 1) { errRow = row; errCol = col; return false; }
                }
            }
        }
    }
    return true;
}

bool checkColumns(int sudoku[9][9], int &errRow, int &errCol) {
    for (int col = 0; col < 9; col++) {
        for (int num = 1; num <= 9; num++) {
            int count = 0;
            for (int row = 0; row < 9; row++) {
                if (num == sudoku[row][col]) {
                    count++;
                    if (count > 1) { errRow = row; errCol = col; return false; }
                }
            }
        }
    }
    return true;
}

bool checkBoxes(int sudoku[9][9], int &errRow, int &errCol) {
    for (int boxRow = 0; boxRow < 9; boxRow += 3) {
        for (int boxCol = 0; boxCol < 9; boxCol += 3) {
            for (int num = 1; num <= 9; num++) {
                int count = 0;
                for (int i = 0; i < 3; i++) {
                    for (int j = 0; j < 3; j++) {
                        if (num == sudoku[boxRow + i][boxCol + j]) {
                            count++;
                            if (count > 1) { errRow = boxRow + i; errCol = boxCol + j; return false; }
                        }
                    }
                }
            }
        }
    }
    return true;
}

// The puzzle is solved when no cell is empty and all three checks pass.
bool isSolved() {
    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++)
            if (board[r][c] == 0) return false;

    int er, ec;
    return checkRows(board, er, ec) && checkColumns(board, er, ec) && checkBoxes(board, er, ec);
}

// Does the number in this cell repeat in its row, column or 3x3 box?
bool isConflict(int r, int c) {
    int v = board[r][c];
    if (v == 0) return false;

    for (int i = 0; i < 9; i++) {
        if (i != c && board[r][i] == v) return true;   // same row
        if (i != r && board[i][c] == v) return true;   // same column
    }
    int boxRow = r - r % 3, boxCol = c - c % 3;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if ((boxRow + i != r || boxCol + j != c) && board[boxRow + i][boxCol + j] == v)
                return true;                           // same 3x3 box
    return false;
}

// ============================================================
//  SCREENS
// ============================================================
void clearScreen() {
    if (FANCY) cout << "\033[2J\033[H";
}

void printBanner(const string &title) {
    cout << "\n";
    cout << "  " << CYAN << "=================================" << RESET << "\n";
    cout << "  " << GOLD << BOLD << "   " << title << RESET << "\n";
    cout << "  " << CYAN << "=================================" << RESET << "\n";
}

void printBoard() {
    const char* border = "    +---------+---------+---------+";

    cout << GRAY << "       1  2  3   4  5  6   7  8  9" << RESET << "\n";
    for (int r = 0; r < 9; r++) {
        if (r % 3 == 0) cout << CYAN << border << RESET << "\n";
        cout << GRAY << " " << r + 1 << "  " << RESET << CYAN << "|" << RESET;
        for (int c = 0; c < 9; c++) {
            int v = board[r][c];
            if (v == 0)
                cout << GRAY << " . " << RESET;                                   // empty cell
            else if (isConflict(r, c) || wrongMark[r][c])
                cout << RED << BOLD << "[" << v << "]" << RESET;                  // problem
            else if (puzzle[r][c] != 0)
                cout << BOLD << " " << v << " " << RESET;                         // starting number
            else
                cout << GOLD << " " << v << " " << RESET;                         // player's number
            if (c % 3 == 2) cout << CYAN << "|" << RESET;
        }
        cout << "\n";
    }
    cout << CYAN << border << RESET << "\n";
}

void printTime() {
    int seconds = (int)difftime(time(0), startTime);
    int m = seconds / 60, s = seconds % 60;
    cout << (m < 10 ? "0" : "") << m << ":" << (s < 10 ? "0" : "") << s;
}

void drawGame(int level) {
    clearScreen();
    printBanner(string("S U D O K U  -  ") + LEVEL_NAMES[level]);

    cout << "\n  " << GRAY << "Time " << RESET; printTime();
    cout << GRAY << "   Moves " << RESET << moves
         << GRAY << "   Hints " << RESET << hints
         << GRAY << "   Mistakes " << RESET << mistakes << "\n\n";

    printBoard();

    cout << "\n  " << GOLD << message << RESET << "\n\n";
    cout << "  " << GRAY << "Place a number:  row column number   (example: 3 5 7)\n"
         << "  Clear a cell:    row column 0\n"
         << "  Commands:  h hint   c check   u undo   n new   q menu" << RESET << "\n\n";
    cout << "  Your move > ";
}

void showWinScreen(int level) {
    clearScreen();
    printBanner(string("S U D O K U  -  ") + LEVEL_NAMES[level]);
    cout << "\n";
    printBoard();
    cout << "\n  " << GREEN << BOLD << "YOU SOLVED IT!  Every row, column and box is correct." << RESET << "\n\n";
    cout << "  Time      : "; printTime(); cout << "\n";
    cout << "  Moves     : " << moves << "\n";
    cout << "  Hints     : " << hints << "\n";
    cout << "  Mistakes  : " << mistakes << "\n\n";
    cout << "  " << GRAY << "Press ENTER to go back to the menu..." << RESET;
    string line;
    getline(cin, line);
}
