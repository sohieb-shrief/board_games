// FCAI CS213 - Assignment 3 | Board Games Collection
#include "SUS_Game.h"
#include <cctype>
#include <iostream>
#include <limits>
#include <random>

// ==================== SUSBoard ====================

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

int SUSBoard::count_all_sus() const {
    int total = 0;

    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S') {
            ++total;
        }
        if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S') {
            ++total;
        }
    }

    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') {
        ++total;
    }
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') {
        ++total;
    }

    return total;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y) || board[x][y] != BLANK || (letter != 'S' && letter != 'U')) {
        return false;
    }

    int before = count_all_sus();
    board[x][y] = letter;
    int after = count_all_sus();

    int player_idx = n_moves % 2;
    int gained = after - before;
    scores[player_idx] += gained;
    move_points.emplace_back(player_idx, gained);

    ++n_moves;
    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK || move_points.empty()) {
        return false;
    }

    board[x][y] = BLANK;
    auto last = move_points.back();
    move_points.pop_back();
    scores[last.first] -= last.second;
    --n_moves;
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 9) {
        return false;
    }
    int idx = (player.get_symbol() == '1') ? 0 : 1;
    return scores[idx] > scores[1 - idx];
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 9) {
        return false;
    }
    int idx = (player.get_symbol() == '1') ? 0 : 1;
    return scores[idx] < scores[1 - idx];
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    if (n_moves < 9) {
        return false;
    }
    return scores[0] == scores[1];
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, 'S');
                moves.emplace_back(i, j, 'U');
            }
        }
    }
    return moves;
}

int SUSBoard::get_score(int player_index) const {
    if (player_index < 0 || player_index > 1) return 0;
    return scores[player_index];
}

// ==================== SUSRandomPlayer ====================

SUSRandomPlayer::SUSRandomPlayer(std::string name, char symbol)
    : bgf::RandomPlayer<char>(std::move(name), symbol) {
}

std::optional<bgf::Move<char>> SUSRandomPlayer::choose_move() {
    const bgf::Board<char>* b = this->get_board_ptr();
    if (!b) return std::nullopt;

    std::vector<bgf::Move<char>> moves = b->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    static thread_local std::mt19937 rng{ std::random_device{}() };
    std::uniform_int_distribution<std::size_t> dist(0, moves.size() - 1);
    return moves[dist(rng)];
}

// ==================== SUSConsoleUI ====================

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<SUSRandomPlayer>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    if (const auto* sus_board = dynamic_cast<const SUSBoard*>(player.get_board_ptr())) {
        std::cout << "\n[Scores -> Player 1: " << sus_board->get_score(0)
                  << " | Player 2: " << sus_board->get_score(1) << "]\n";
    }

    int x, y;
    char letter;
    std::cout << player.get_name() << ", enter row (0-2), col (0-2), and letter (S or U): ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 ||
           (std::toupper(static_cast<unsigned char>(letter)) != 'S' &&
            std::toupper(static_cast<unsigned char>(letter)) != 'U')) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0-2), col (0-2), and S or U: ";
    }

    return bgf::Move<char>(x, y, static_cast<char>(std::toupper(static_cast<unsigned char>(letter))));
}
