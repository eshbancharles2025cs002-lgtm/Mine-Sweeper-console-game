// Undo system for Minesweeper
// Save previous game states
// Restore the previous state
#include "Minesweeper.h"
#include <iostream>
using namespace std;

void Minesweeper::saveState() {
    history.push({renderBoard, safeCellsLeft});
}

void Minesweeper::undo() {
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
