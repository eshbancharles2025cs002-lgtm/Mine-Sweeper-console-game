// Minesweeper gameplay
// Handle player input
// Reveal cells and place flags
// Check win and lose conditions
#include "Minesweeper.h"
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

void Minesweeper::openCell(int r, int c) {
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

void Minesweeper::flagCell(int r, int c) {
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

void Minesweeper::play() {
    cout << "\nBoard: " << rows << "x" << cols << ", Mines: " << mines << "\n";

    while (!gameOver && !won) {
        printBoard();
        cout << "Commands: r row col | f row col | u (undo) | q (quit)\n> ";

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

