#include "Game.h"
#include "AI.h"
#include <iostream>
#include <limits>
#include <cstdlib>

int Game::readMove(char symbol) {
    int pos;
    while (true) {
        std::cout << "Lojtari " << symbol << ", zgjidhni pozicionin (1-9): ";
        if (std::cin >> pos && pos >= 1 && pos <= 9 && board_.at(pos - 1) == ' ')
            return pos;
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Pozicion i pavlefshëm, provoni përsëri.\n";
    }
}

void Game::playRound(bool vsComputer) {
    board_.reset();
    char turn = 'X';
    while (true) {
        board_.print();
        int pos;
        if (vsComputer && turn == 'O') {
            pos = bestMove(board_, 'O');
            std::cout << "Kompjuteri luan: " << pos << "\n";
        } else {
            pos = readMove(turn);
        }
        board_.place(pos, turn);

        if (board_.winner() != ' ') {
            board_.print();
            std::cout << "Fitoi lojtari " << board_.winner() << "!\n";
            return;
        }
        if (board_.isFull()) {
            board_.print();
            std::cout << "Barazim!\n";
            return;
        }
        turn = (turn == 'X') ? 'O' : 'X';
    }
}

void Game::run() {
    char again = 'p';
    while (again == 'p' || again == 'P') {
        int mode = 0;
        std::cout << "=== TIC-TAC-TOE ===\n1) Dy lojtarë\n2) Kundër kompjuterit\nZgjedhja: ";
        if (!(std::cin >> mode)) {
            if (std::cin.eof()) std::exit(0);
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            mode = 1;
        }
        playRound(mode == 2);

        std::cout << "Lojë e re? (p/j): ";
        if (!(std::cin >> again)) {
            if (std::cin.eof()) std::exit(0);
            break;
        }
    }
    std::cout << "Faleminderit që luajtët!\n";
}
