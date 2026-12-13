#include "FiveByFive_XO.h"
#include <iostream>
#include <limits>

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || n_moves >= 24) {
        return false;
    }
    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

int FiveByFiveBoard::count_three_in_a_row(char symbol) const {
    int count = 0;

    // Check rows
    for (int i = 0; i < 5; ++i){
        for (int j = 0; j <= 2; ++j) {
            if (board[i][j] == symbol && board[i][j + 1] == symbol && board[i][j + 2] == symbol) {
                ++count;
            }
        }
    }

    // Check columns
    for (int j = 0; j < 5; ++j) {
        for (int i = 0; i <= 2; ++i) {
            if (board[i][j] == symbol && board[i + 1][j] == symbol && board[i + 2][j] == symbol) {
                ++count;
            }
        }
    }

    // Check main diagonals (top-left to bottom-right)
    for (int i = 0; i <= 2; ++i) {
        for (int j = 0; j <= 2; ++j) {
            if (board[i][j] == symbol && board[i + 1][j + 1] == symbol && board[i + 2][j + 2] == symbol) {
                ++count;
            }
        }
    }

    // Check anti-diagonals (top-right to bottom-left)
    for (int i = 0; i <= 2; ++i) {
        for (int j = 2; j <= 4; ++j) {
            if (board[i][j] == symbol && board[i + 1][j - 1] == symbol && board[i + 2][j - 2] == symbol) {
                ++count;
            }
        }
    }

    return count;
}
bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24 ) {
        return false; // Not enough moves to have a win
    }
    char my_symbol = player.get_symbol();
    char opp_symbol = (my_symbol == 'X') ? 'O' : 'X';
    return count_three_in_a_row(my_symbol) > count_three_in_a_row(opp_symbol);
}
bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) {
        return false; // Not enough moves to have a draw
    }
    char my_symbol = player.get_symbol();
    char opp_symbol = (my_symbol == 'X') ? 'O' : 'X';
    return count_three_in_a_row(my_symbol) == count_three_in_a_row(opp_symbol);
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 24) {
        return false; // Not enough moves to have a lose
    }
    char my_symbol = player.get_symbol();
    char opp_symbol = (my_symbol == 'X') ? 'O' : 'X';
    return count_three_in_a_row(my_symbol) < count_three_in_a_row(opp_symbol);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> valid_moves;
    if (n_moves >= 24) return valid_moves;

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (board[i][j] == BLANK) {
                valid_moves.emplace_back(i, j, symbol);
            }
        }
    }
    return valid_moves;
}
FiveByFiveConsoleUI::FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(5) {
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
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
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}