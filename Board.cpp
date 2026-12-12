// Board creation, mine placement, and neighbor calculations
#include "Minesweeper.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>
using namespace std;

Minesweeper::Minesweeper(int difficulty) {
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

void Minesweeper::placeMines() {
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

bool Minesweeper::isValid(int r, int c) {
    return r >= 0 && r < rows && c >= 0 && c < cols;
}

int Minesweeper::countNeighborMines(int r, int c) {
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

void Minesweeper::calculateNumbers() {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (internalBoard[r][c] != -1) {
                internalBoard[r][c] = countNeighborMines(r, c);
            }
        }
    }
}

void Minesweeper::printBoard() {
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

void Minesweeper::revealCell(int r, int c) {
    if (internalBoard[r][c] == 0) {
        renderBoard[r][c] = '.';
    }
    else {
        renderBoard[r][c] = '0' + internalBoard[r][c];
    }
    safeCellsLeft--;
}

void Minesweeper::showAllMines() {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (internalBoard[r][c] == -1) {
                renderBoard[r][c] = '*';
            }
        }
    }
}

