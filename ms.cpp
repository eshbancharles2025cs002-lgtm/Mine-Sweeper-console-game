#include <iostream>
#include <iomanip>
#include <vector>
#include <queue>
#include <cstdlib>
#include <ctime>
using namespace std;

const int MAX_SIZE = 16;
struct Cell {
    int row;
    int col;
};

class Minesweeper {
private:
    int rows;
    int cols;
    int mines;
    int internalBoard[MAX_SIZE][MAX_SIZE]; 
    vector<vector<char>> renderBoard;      
        bool gameOver;
    bool won;
    int safeCellsLeft;

public:
    
    Minesweeper(int difficulty) {
        if (difficulty == 1) {
            rows = 9;  cols = 9;  mines = 10;
        } 
        else if (difficulty == 2) {
            rows = 12; cols = 12; mines = 25;
        } 
        else 
        {
            rows = 16; cols = 16; mines = 40;
        }

        gameOver = false;
        won = false;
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
         else
          {
            renderBoard[r][c] = '0' + internalBoard[r][c];
        }
        safeCellsLeft--;
    }

    void openEmptyCells(int startRow, int startCol) {
        queue<Cell> q;

        revealCell(startRow, startCol);
        if (internalBoard[startRow][startCol] != 0) {
            return; 
        }
        q.push({startRow, startCol});

        while (!q.empty()) {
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
    }

    void showAllMines() {
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (internalBoard[r][c] == -1 && renderBoard[r][c] == '#') {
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
            renderBoard[r][c] = '*';
            showAllMines();
        }
         else {
            openEmptyCells(r, c);
            if (safeCellsLeft == 0) {
                won = true;
            }
        }
    }

    void flagCell(int r, int c) {
        if (renderBoard[r][c] == '#')
         {
            renderBoard[r][c] = 'F';
        } 
        else if (renderBoard[r][c] == 'F') 
        {
            renderBoard[r][c] = '#';
        } 
        else 
        {
            cout << "You can't flag an open cell.\n";
        }
    }

    void play() {
        cout << "\nBoard: " << rows << "x" << cols << ", Mines: " << mines << "\n";

        while (!gameOver && !won) {
            printBoard();

            char choice;
            cout << "Do you want to (O)pen or (F)lag a cell? ";
            cin >> choice;
            if (choice != 'o' && choice != 'O' && choice != 'f' && choice != 'F') {
                cout << "Please type O or F.\n";
                continue;
            }

            int row, col;
            cout << "Enter row number (1-" << rows << "): ";
            cin >> row;
            cout << "Enter column number (1-" << cols << "): ";
            cin >> col;

            if (cin.fail()) 
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Please enter numbers only.\n";
                continue;
            }
            row--;
            col--;

            if (!isValid(row, col)) 
            {
                cout << "That cell is outside the board. Try again.\n";
                continue;
            }

            if (choice == 'o' || choice == 'O') {
                openCell(row, col);
            } else
             {
                flagCell(row, col);
            }
        }

        printBoard();
        if (won) {
            cout << "Congratulations! You opened all safe cells. YOU WIN!\n";
        } else {
            cout << "BOOM! You hit a mine. GAME OVER!\n";
        }
    }
};

int chooseDifficulty() 
{
    int level = 0;
    while (level < 1 || level > 3) {
        cout << "Choose difficulty level:\n";
        cout << "  1. Easy   (9x9 board, 10 mines)\n";
        cout << "  2. Medium (12x12 board, 25 mines)\n";
        cout << "  3. Hard   (16x16 board, 40 mines)\n";
        cout << "Your choice: ";
        cin >> level;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            level = 0;
        }
    }
    return level;
}

int main() 
{
    srand(time(0));
    cout << "===== MINESWEEPER =====\n";
    int level = chooseDifficulty();
    Minesweeper game(level);
    game.play();
    return 0;
}
