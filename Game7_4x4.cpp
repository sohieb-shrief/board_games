#include "Game7_4x4.h"
#include <cstdlib> // std::abs
#include <iostream>
#include <limits>

FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, BLANK) {
    // Starting layout shown in the assignment PDF.
    board[0] = {'O', 'X', 'O', 'X'};
    board[3] = {'X', 'O', 'X', 'O'};
    n_moves = 8;
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    const int toRow = move.get_x();
    const int toCol = move.get_y();
    const auto from = move.get_origin();
    const int fromRow = from->first;
    const int fromCol = from->second;
    const char symbol = move.get_symbol();

    if (!in_bounds(fromRow, fromCol) || !in_bounds(toRow, toCol)) return false;
    if (fromRow == toRow && fromCol == toCol) return false;
    if (board[fromRow][fromCol] != symbol || board[toRow][toCol] != BLANK) return false;

    // Exactly one horizontal or vertical square; diagonal moves and jumps are illegal.
    const int distance = std::abs(fromRow - toRow) + std::abs(fromCol - toCol);
    if (distance != 1) return false;

    board[fromRow][fromCol] = BLANK;
    board[toRow][toCol] = symbol;
    ++n_moves;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    const char s = player.get_symbol();

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c <= 1; ++c)
            if (board[r][c] == s && board[r][c + 1] == s && board[r][c + 2] == s) return true;
    }

    for (int c = 0; c < 4; ++c) {
        for (int r = 0; r <= 1; ++r)
            if (board[r][c] == s && board[r + 1][c] == s && board[r + 2][c] == s) return true;
    }

    // Every length-three diagonal segment in the 4x4 grid.
    for (int r = 0; r <= 1; ++r) {
        for (int c = 0; c <= 1; ++c) {
            if (board[r][c] == s && board[r + 1][c + 1] == s && board[r + 2][c + 2] == s) return true;
            if (board[r][c + 2] == s && board[r + 1][c + 1] == s && board[r + 2][c] == s) return true;
        }
    }
    return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    // GameEngine calls is_draw() for the player who just moved.
    // If the opponent has no legal move, the game ends as a draw.
    const char nextSymbol = (player.get_symbol() == 'X') ? 'O' : 'X';
    return get_valid_moves(nextSymbol).empty();
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    const int dr[] = {-1, 1, 0, 0};
    const int dc[] = {0, 0, -1, 1};

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (board[r][c] != symbol) continue;
            for (int d = 0; d < 4; ++d) {
                const int nr = r + dr[d];
                const int nc = c + dc[d];
                if (in_bounds(nr, nc) && board[nr][nc] == BLANK)
                    moves.emplace_back(nr, nc, symbol, r, c);
            }
        }
    }
    return moves;
}

FourByFourUI::FourByFourUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourUI::setup_players() {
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

std::optional<bgf::Move<char>> FourByFourUI::get_human_move(const bgf::Player<char>& player) {
    int fromRow, fromCol, toRow, toCol;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter FROM row and column, then TO row and column (0-3): ";
    if (!(std::cin >> fromRow >> fromCol >> toRow >> toCol)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    if (fromRow < 0 || fromRow > 3 || fromCol < 0 || fromCol > 3 ||
        toRow < 0 || toRow > 3 || toCol < 0 || toCol > 3) return std::nullopt;
    return bgf::Move<char>(toRow, toCol, player.get_symbol(), fromRow, fromCol);
}
