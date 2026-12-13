#include "Word_XO.h"
#include <cctype>  
#include <fstream>  
#include <iostream>
#include <limits>

WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, BLANK) {
    std::ifstream file("dic.txt");
    std::string word;
    while (file >> word) {
        for (auto& c : word) {
            c = std::tolower(c);
        }
        dictionary.insert(word);
    }
}

bool WordBoard::is_valid_word(char a, char b, char c) const {
    std::string word;
    word += std::tolower(a);
    word += std::tolower(b);
    word += std::tolower(c);
    return dictionary.find(word) != dictionary.end();
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = static_cast<char>(std::tolower(static_cast<unsigned char>(symbol)));    
    ++n_moves;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {

    for (int i = 0; i < 3; ++i) {
        if (is_valid_word(board[i][0], board[i][1], board[i][2]) ||
            is_valid_word(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }

    return is_valid_word(board[0][0], board[1][1], board[2][2]) ||
           is_valid_word(board[0][2], board[1][1], board[2][0]);
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == BLANK) {
                for (char ch = 'a'; ch <= 'z'; ++ch) {
                    moves.emplace_back(i, j, ch);
                }
            }
        }
    }
    return moves;
}

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name() << ", enter x, y (0 to 2), and a letter (a to z): ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 || !std::isalpha(static_cast<unsigned char>(letter))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter x (0-2), y (0-2), and a letter (a-z): ";
    }
    return bgf::Move<char>(x, y, letter);
}