#include <iostream>
#include <iomanip>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <sstream>
#include <chrono>
#include <cstdlib>
#include <ctime>
using namespace std;

const int MAX_SIZE = 16;
const int MAX_UNDO = 3;
const int MAX_HINT = 3;

struct Cell {
    int row;
    int col;
};

struct State {
    vector<vector<char>> board;
    int safeCellsLeft;
};

class Minesweeper {
private:
    int rows;
    int cols;
    int mines;
    int internalBoard[MAX_SIZE][MAX_SIZE];
    vector<vector<char>> renderBoard;
    stack<State> history;
    int undosUsed;
    int hintsUsed;
    bool gameOver;
    bool won;
    int safeCellsLeft;

    void saveState() {
        history.push({renderBoard, safeCellsLeft});
    }

public:
    Minesweeper(int difficulty) {
        if (difficulty == 1) {
            rows = 9;  cols = 9;  mines = 10;
        }
        else if (difficulty == 2) {
            rows = 12; cols = 12; mines = 25;
        }
        else {
            rows = 16; cols = 16; mines = 40;
        }

        gameOver = false;
        won = false;
        undosUsed = 0;
        hintsUsed = 0;
        safeCellsLeft = rows * cols - mines;

        for (int r = 0; r < MAX_SIZE; r++) {
            for (int c = 0; c < MAX_SIZE; c++) {
                internalBoard[r][c] = 0;
            }
        }
        renderBoard = vector<vector<char>>(rows, vector<char>(cols, '#'));

        placeMines();
        calculateNumbers();
    }

    void placeMines() {
        int placed = 0;
        while (placed < mines) {
            int r = rand() % rows;
            int c = rand() % cols;
            if (internalBoard[r][c] != -1) {
                internalBoard[r][c] = -1;
                placed++;
            }
        }
    }

    bool isValid(int r, int c) {
        return r >= 0 && r < rows && c >= 0 && c < cols;
    }

    int countNeighborMines(int r, int c) {
        int count = 0;
        for (int dr = -1; dr <= 1; dr++) {
            for (int dc = -1; dc <= 1; dc++) {
                int nr = r + dr;
                int nc = c + dc;
                if (isValid(nr, nc) && internalBoard[nr][nc] == -1) {
                    count++;
                }
            }
        }
        return count;
    }

    void calculateNumbers() {
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (internalBoard[r][c] != -1) {
                    internalBoard[r][c] = countNeighborMines(r, c);
                }
            }
        }
    }

    void printBoard() {
        cout << "\n    ";
        for (int c = 0; c < cols; c++) {
            cout << setw(3) << c + 1;
        }
        cout << "\n";
        for (int r = 0; r < rows; r++) {
            cout << setw(3) << r + 1 << " ";
            for (int c = 0; c < cols; c++) {
                cout << setw(3) << renderBoard[r][c];
            }
            cout << "\n";
        }
        cout << "\n";
    }

    void revealCell(int r, int c) {
        if (internalBoard[r][c] == 0) {
            renderBoard[r][c] = '.';
        }
        else {
            renderBoard[r][c] = '0' + internalBoard[r][c];
        }
        safeCellsLeft--;
    }

    size_t cascadeBFS(int startRow, int startCol) {
        queue<Cell> q;
        size_t biggest = 0;

        revealCell(startRow, startCol);
        if (internalBoard[startRow][startCol] != 0) {
            return biggest;
        }
        q.push({startRow, startCol});

        while (!q.empty()) {
            if (q.size() > biggest) biggest = q.size();
            Cell current = q.front();
            q.pop();

            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    int nr = current.row + dr;
                    int nc = current.col + dc;

                    if (isValid(nr, nc) && renderBoard[nr][nc] == '#') {
                        revealCell(nr, nc);
                        if (internalBoard[nr][nc] == 0) {
                            q.push({nr, nc});
                        }
                    }
                }
            }
        }
        return biggest;
    }

    size_t cascadeDFS(int startRow, int startCol) {
        stack<Cell> s;
        size_t biggest = 0;

        revealCell(startRow, startCol);
        if (internalBoard[startRow][startCol] != 0) {
            return biggest;
        }
        s.push({startRow, startCol});

        while (!s.empty()) {
            if (s.size() > biggest) biggest = s.size();
            Cell current = s.top();
            s.pop();

            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    int nr = current.row + dr;
                    int nc = current.col + dc;

                    if (isValid(nr, nc) && renderBoard[nr][nc] == '#') {
                        revealCell(nr, nc);
                        if (internalBoard[nr][nc] == 0) {
                            s.push({nr, nc});
                        }
                    }
                }
            }
        }
        return biggest;
    }

    void benchmark() {
        const int RUNS = 10000;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                internalBoard[r][c] = 0;
            }
        }

        cout << "\nBenchmark: " << rows << "x" << cols << " board with no mines, "
             << RUNS << " runs each\n";

        for (int method = 1; method <= 2; method++) {
            size_t biggest = 0;
            auto start = chrono::steady_clock::now();

            for (int i = 0; i < RUNS; i++) {
                renderBoard = vector<vector<char>>(rows, vector<char>(cols, '#'));
                safeCellsLeft = rows * cols;
                biggest = (method == 1) ? cascadeBFS(0, 0) : cascadeDFS(0, 0);
            }

            auto end = chrono::steady_clock::now();
            double timeTaken = chrono::duration<double, micro>(end - start).count() / RUNS;

            cout << (method == 1 ? "BFS (queue): " : "DFS (stack): ")
                 << fixed << setprecision(2) << timeTaken << " microseconds per cascade, "
                 << "max cells stored = " << biggest
                 << ", cells opened = " << rows * cols - safeCellsLeft << "\n";
        }
    }

    void showAllMines() {
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (internalBoard[r][c] == -1) {
                    renderBoard[r][c] = '*';
                }
            }
        }
    }

    void openCell(int r, int c) {
        if (renderBoard[r][c] == 'F') {
            cout << "That cell is flagged. Remove the flag first.\n";
        }
        else if (renderBoard[r][c] != '#') {
            cout << "That cell is already open.\n";
        }
        else if (internalBoard[r][c] == -1) {
            gameOver = true;
            showAllMines();
        }
        else {
            saveState();
            cascadeBFS(r, c);
            if (safeCellsLeft == 0) {
                won = true;
            }
        }
    }

    void flagCell(int r, int c) {
        if (renderBoard[r][c] == '#') {
            saveState();
            renderBoard[r][c] = 'F';
        }
        else if (renderBoard[r][c] == 'F') {
            saveState();
            renderBoard[r][c] = '#';
        }
        else {
            cout << "You can't flag an open cell.\n";
        }
    }

    void undo() {
        if (undosUsed == MAX_UNDO) {
            cout << "No undos left.\n";
        }
        else if (history.empty()) {
            cout << "Nothing to undo.\n";
        }
        else {
            renderBoard = history.top().board;
            safeCellsLeft = history.top().safeCellsLeft;
            history.pop();
            undosUsed++;
            cout << "Undone. Undos left: " << MAX_UNDO - undosUsed << "\n";
        }
    }

    void hint() {
        if (hintsUsed == MAX_HINT) {
            cout << "No hints left.\n";
            return;
        }

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                // find a cell that is hidden and is not a mine
                if (renderBoard[r][c] == '#' && internalBoard[r][c] != -1) {
                    hintsUsed++;
                    cout << "Hint: opened row " << r + 1 << ", column " << c + 1
                         << ". Hints left: " << MAX_HINT - hintsUsed << "\n";
                    openCell(r, c);
                    return;
                }
            }
        }
        cout << "No hint available. Check your flags.\n";
    }

    void play() {
        cout << "\nBoard: " << rows << "x" << cols << ", Mines: " << mines << "\n";

        while (!gameOver && !won) {
            printBoard();
            cout << "Commands: r row col | f row col | u (undo) | h (hint) | q (quit)\n> ";

            string line;
            if (!getline(cin, line)) return;

            stringstream input(line);
            char command = ' ';
            input >> command;

            if (command == 'q') {
                cout << "You quit the game.\n";
                return;
            }
            if (command == 'u') {
                undo();
                continue;
            }
            if (command == 'h') {
                hint();
                continue;
            }
            if (command != 'r' && command != 'f') {
                cout << "Unknown command.\n";
                continue;
            }

            int row, col;
            if (!(input >> row >> col)) {
                cout << "Type it like this: " << command << " 3 4\n";
                continue;
            }
            row--;
            col--;

            if (!isValid(row, col)) {
                cout << "That cell is outside the board. Try again.\n";
                continue;
            }

            if (command == 'r') {
                openCell(row, col);
            }
            else {
                flagCell(row, col);
            }
        }

        printBoard();
        if (won) {
            cout << "Congratulations! You opened all safe cells. YOU WIN!\n";
        }
        else {
            cout << "BOOM! You hit a mine. GAME OVER!\n";
        }
    }
};

int chooseDifficulty() {
    while (true) {
        cout << "Choose an option:\n";
        cout << "  1. Easy   (9x9 board, 10 mines)\n";
        cout << "  2. Medium (12x12 board, 25 mines)\n";
        cout << "  3. Hard   (16x16 board, 40 mines)\n";
        cout << "  4. Benchmark BFS vs DFS\n";
        cout << "Your choice: ";

        string line;
        if (!getline(cin, line)) return 0;

        stringstream input(line);
        int level;
        if (input >> level && level >= 1 && level <= 4) {
            return level;
        }
    }
}

int main() {
    srand(time(0));
    cout << "===== MINESWEEPER =====\n";
    int level = chooseDifficulty();

    if (level == 0) return 0;

    if (level == 4) {
        Minesweeper test(3);
        test.benchmark();
        return 0;
    }

    Minesweeper game(level);
    game.play();
    return 0;
}
