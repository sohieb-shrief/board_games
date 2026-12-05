#include "Numerical_XO.h"
#include <iostream>
#include <limits>

NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, BLANK) {
}
bool NumericalBoard::is_line_15(int a, int b, int c) const {
    if (a == 0 || b == 0 || c == 0) {
        return false;
    }
    else {
        return (a + b + c) == 15;
    }
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || used_numbers.count(num) > 0 || num < 1 || num > 9 ) {
        return false;
    }
    
    if (n_moves % 2 == 0 && num % 2 == 0) return false; 
    if (n_moves % 2 == 1 && num % 2 != 0) return false;

    board[x][y] = num;
    used_numbers.insert(num);
    ++n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {

    for (int i = 0; i < 3; ++i) {
        if (is_line_15(board[i][0], board[i][1], board[i][2]) ||
            is_line_15(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }

    return is_line_15(board[0][0], board[1][1], board[2][2]) ||
        is_line_15(board[0][2], board[1][1], board[2][0]);
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    int start = (symbol % 2 != 0) ? 1 : 2; 

    for (int num = start; num <= 9; num += 2) {
        if (used_numbers.count(num) == 0) {
            for (int i = 0; i < 3; ++i) {
                for (int j = 0; j < 3; ++j) {
                    if (board[i][j] == BLANK) {
                        moves.emplace_back(i, j, num);
                    }
                }
            }
        }
    }
    return moves;
}

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1 (Odd: 1,3,5,7,9)", 1),
        create_player("Player 2 (Even: 2,4,6,8)", 2)
    };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x, y, num;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x, y, and num (0 to 2, 1 to 9): ";

    while (!(std::cin >> x >> y >> num) || x < 0 || x > 2 || y < 0 || y > 2 || num < 1 || num > 9) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter x (0-2), y (0-2), and num (1-9): ";
    }

    return bgf::Move<int>(x, y, num);
}