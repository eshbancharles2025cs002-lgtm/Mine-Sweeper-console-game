// Minesweeper project header file
#ifndef MINESWEEPER_H
#define MINESWEEPER_H

#include <cstddef>
#include <vector>
#include <stack>

const int MAX_SIZE = 16;
const int MAX_UNDO = 3;

struct Cell {
    int row;
    int col;
};

struct State {
    std::vector<std::vector<char>> board;
    int safeCellsLeft;
};

class Minesweeper {
private:
    int rows;
    int cols;
    int mines;
    int internalBoard[MAX_SIZE][MAX_SIZE];
    std::vector<std::vector<char>> renderBoard;
    std::stack<State> history;
    int undosUsed;
    bool gameOver;
    bool won;
    int safeCellsLeft;

    void saveState();

public:
    Minesweeper(int difficulty);
    void placeMines();
    bool isValid(int r, int c);
    int countNeighborMines(int r, int c);
    void calculateNumbers();
    void printBoard();
    void revealCell(int r, int c);
    void showAllMines();

    std::size_t cascadeBFS(int startRow, int startCol);
    std::size_t cascadeDFS(int startRow, int startCol);
    void benchmark();

    void undo();

    void openCell(int r, int c);
    void flagCell(int r, int c);
    void play();
};

#endif
