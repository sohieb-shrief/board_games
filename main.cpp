#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical_XO.h"
#include  "Memory_XO.h"
#include "FiveByFive_XO.h"
#include "Word_XO.h"
#include "Diamond_Game.h"
#include "Misere_Game.h"
#include "Game7_4x4.h"
#include "Game8_Pyramid.h"
#include "FourInARow_Game.h"
#include "SUS_Game.h"
#include "Infinity_XO.h"
#include <iostream>

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical_xo() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_memory_xo() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_five_by_five_xo() {
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word_xo() {
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond_game() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misere_game() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_by_four_game() {
    auto ui = std::make_shared<FourByFourUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid_game() {
    auto ui = std::make_shared<PyramidUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_a_row_game() {
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_sus_game() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_infinity_xo() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "Grouped Games:\n"
            << "==============================\n"
            << "1. Classic X-O (3x3)\n"
            << "2. Numerical X-O (3x3)\n"
            << "3. Memory X-O (3x3)\n"
            << "4. Infinity X-O (3x3)\n"
            << "==============================\n"
            << "Individual Games:\n"
            << "==============================\n"
            << "5. Five-by-Five X-O (5x5)\n"
            << "6. Word X-O (3x3)\n"
            << "7. Diamond Game (5x5)\n"
            << "8. Misere Game (3x3)\n"
            << "9. Four-by-Four Game (4x4)\n"
            << "10. Pyramid Game (5x5)\n"
            << "11. Four in a Row (4x4)\n"
            << "12. SUS Game (5x5)\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_xo();
            break;
        case 2:
            play_numerical_xo();
            break;
        case 3:
            play_memory_xo();
            break;
        case 4:
            play_infinity_xo();
            break;
        case 5:
            play_five_by_five_xo();
            break;
        case 6:
            play_word_xo();
            break;
        case 7:
            play_diamond_game();
            break;
        case 8:
            play_misere_game();
            break;
        case 9:
            play_four_by_four_game();
            break;
        case 10:
            play_pyramid_game();
            break;
        case 11:
            play_four_in_a_row_game();
            break;
        case 12:
            play_sus_game();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}