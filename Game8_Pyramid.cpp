#include "Game8_Pyramid.h"
#include <iostream>
#include <limits>

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, BLANK) {}

bool PyramidBoard::is_playable(int row, int col) const {
    if (!in_bounds(row, col)) return false;
    if (row == 0) return col == 2;
    if (row == 1) return col >= 1 && col <= 3;
    return row == 2;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    const int row = move.get_x();
    const int col = move.get_y();
    const char symbol = move.get_symbol();
    if (!is_playable(row, col) || board[row][col] != BLANK) return false;
    if (symbol != 'X' && symbol != 'O') return false;
    board[row][col] = symbol;
    ++n_moves;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    const char s = player.get_symbol();
    const int lines[][3][2] = {
        // Three horizontal cells in the middle row.
        {{1,1},{1,2},{1,3}},
        // Three-cell horizontal windows along the five-cell base.
        {{2,0},{2,1},{2,2}}, {{2,1},{2,2},{2,3}}, {{2,2},{2,3},{2,4}},
        // Vertical and diagonal lines through the top cell.
        {{0,2},{1,2},{2,2}},
        {{0,2},{1,1},{2,0}},
        {{0,2},{1,3},{2,4}}
    };

    for (const auto& line : lines) {
        if (board[line[0][0]][line[0][1]] == s &&
            board[line[1][0]][line[1][1]] == s &&
            board[line[2][0]][line[2][1]] == s) return true;
    }
    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9;
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (is_playable(r, c) && board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

PyramidUI::PyramidUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidUI::setup_players() {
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

std::optional<bgf::Move<char>> PyramidUI::get_human_move(const bgf::Player<char>& player) {
    int row, col;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")"
              << ", enter row and column: top (0,2), middle (1,1)-(1,3), "
              << "base (2,0)-(2,4): ";
    if (!(std::cin >> row >> col)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    if (row < 0 || row > 2 || col < 0 || col > 4) return std::nullopt;
    return bgf::Move<char>(row, col, player.get_symbol());
}

void PyramidUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    if (matrix.size() != 3 || matrix[0].size() != 5) return;
    std::cout << "\n          [" << matrix[0][2] << "]\n";
    std::cout << "      [" << matrix[1][1] << "] [" << matrix[1][2] << "] [" << matrix[1][3] << "]\n";
    std::cout << "  [" << matrix[2][0] << "] [" << matrix[2][1] << "] [" << matrix[2][2]
              << "] [" << matrix[2][3] << "] [" << matrix[2][4] << "]\n\n";
}
