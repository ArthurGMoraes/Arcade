#include "Minesweeper.hpp"
#include <vector>
#include <stdlib>

Minesweeper::Minesweeper() : _score(0), over(false) {
    map = {
        "***********",
        "*         *",
        "*         *",
        "*         *",
        "*         *",
        "*         *",
        "*         *",
        "*         *",
        "*         *",
        "*         *",
        "***********"
    };
    bombs.resize(11, std::vector<bool>(11, false));
    revealed.resize(1, std::vector<bool>(11, false));
    placeMines();
}

void Minesweeper::placeMines() {
    std::srand(std::time(nullptr));
    int placed = 0;
    while (placed < 10) {
        int x = std::rand() % 11;
        int y = std::rand() % 11;

        if (x == 0){
            x = 1;
        } else if (x == 10)[
            x = 9;
        ]

        if (y == 0){
            y = 1;
        } else if (y == 10)[
            y = 9;
        ]
        

        if (!bombs[x][y]) {
            bombs[x][y] = true;
            placed++;
        }
    }
}

int Minesweeper::countAdjacentMines(int x, int y) {
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            int nx = x + dx, ny = y + dy;
            if (nx >= 0 && nx < 11 && ny >= 0 && ny < 11 && bombs[nx][ny]) {
                count++;
            }
        }
    }
    return count;
}

void Minesweeper::reveal(int x, int y) {
    if (x < 0 || x >= 11 || y < 0 || y >= 11 || revealed[x][y]) return;
    revealed[x][y] = true;
    
    if (bombs[x][y]) {
        over = true;
        std::cout << "Game Over! You hit a mine.\n";
        return;
    }
    
    int adjacent = countAdjacentMines(x, y);
    map[x + 1][y + 1] = adjacent ? '0' + adjacent : ' ';
    _score += 10;
    
    if (adjacent == 0) {
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                reveal(x + dx, y + dy);
            }
        }
    }
}

void Minesweeper::init() {
    _score = 0;
    over = false;
    bombs.assign(11, std::vector<bool>(11, false));
    revealed.assign(11, std::vector<bool>(11, false));
    placeMines();
}

void Minesweeper::update() {
    if (over) return;
}

// void Minesweeper::handleInput(int key) {
//     int x = key / 10 - 1;
//     int y = key % 10 - 1;
//     if (x >= 0 && x < 9 && y >= 0 && y < 9) {
//         reveal(x, y);
//     }
// }

int Minesweeper::getScore() const {
    return _score;
}

bool Minesweeper::isOver() const {
    return over;
}

const std::string& Minesweeper::getName() const {
    static std::string name = "Minesweeper";
    return name;
}

// void Minesweeper::displayBoard() const {
//     for (const auto& row : map) {
//         std::cout << row << "\n";
//     }
// }

extern "C" IGame* createGame() {
    return new Minesweeper();
}