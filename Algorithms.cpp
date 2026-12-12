// BFS and DFS algorithms for Minesweeper
// BFS uses Queue
// DFS uses Stack
// Benchmarking of both algorithms
#include "Minesweeper.h"
#include <iostream>
#include <iomanip>
#include <queue>
#include <chrono>
using namespace std;

size_t Minesweeper::cascadeBFS(int startRow, int startCol) {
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

size_t Minesweeper::cascadeDFS(int startRow, int startCol) {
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

void Minesweeper::benchmark() {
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
