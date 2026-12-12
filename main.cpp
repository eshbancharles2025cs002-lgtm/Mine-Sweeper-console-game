// Main function of Minesweeper project
#include "Minesweeper.h"
#include <iostream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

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
