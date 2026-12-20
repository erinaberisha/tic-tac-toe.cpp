#include "Board.h"
#include <iostream>

Board::Board() { reset(); }

void Board::reset() { cells_.fill(' '); }

bool Board::place(int pos, char symbol) {
    if (pos < 1 || pos > 9 || cells_[pos - 1] != ' ') return false;
    cells_[pos - 1] = symbol;
    return true;
}

bool Board::isFull() const {
    for (char c : cells_) if (c == ' ') return false;
    return true;
}

char Board::at(int index) const { return cells_[index]; }

char Board::winner() const {
    static const int lines[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
    for (const auto& l : lines) {
        char a = cells_[l[0]];
        if (a != ' ' && a == cells_[l[1]] && a == cells_[l[2]]) return a;
    }
    return ' ';
}

void Board::print() const {
    std::cout << "\n";
    for (int r = 0; r < 3; ++r) {
        std::cout << " ";
        for (int c = 0; c < 3; ++c) {
            int i = r * 3 + c;
            std::cout << (cells_[i] == ' ' ? char('1' + i) : cells_[i]);
            if (c < 2) std::cout << " | ";
        }
        std::cout << "\n";
        if (r < 2) std::cout << "---+---+---\n";
    }
    std::cout << "\n";
}
