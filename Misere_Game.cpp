#include "Misere_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, ' ')
{
}

bool MisereBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (in_bounds(x, y) && board[x][y] == BLANK)
    {
        board[x][y] = symbol;
        n_moves++;
        return true;
    }

    return false;
}
bool MisereBoard::is_lose(const bgf::Player<char>& player) const
{
    char symbol = player.get_symbol();

    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == symbol &&
            board[i][1] == symbol &&
            board[i][2] == symbol)
            return true;

        if (board[0][i] == symbol &&
            board[1][i] == symbol &&
            board[2][i] == symbol)
            return true;
    }

    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol)
        return true;

    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol)
        return true;

    return false;
}
bool MisereBoard::is_win(const bgf::Player<char>& player) const
{
    return false;
}
bool MisereBoard::is_draw(const bgf::Player<char>& player) const
{
    if (n_moves < 9)
        return false;

    for (int i = 0; i < 3; i++)
    {
        // Check rows
        if (board[i][0] != BLANK &&
            board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
            return false;

        // Check columns
        if (board[0][i] != BLANK &&
            board[0][i] == board[1][i] &&
            board[1][i] == board[2][i])
            return false;
    }

    // Main diagonal
    if (board[0][0] != BLANK &&
        board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
        return false;

    // Other diagonal
    if (board[0][2] != BLANK &&
        board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
        return false;

    return true;
}
std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const
{
    return std::make_unique<MisereBoard>(*this);
}
std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == BLANK)
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

MisereConsoleUI::MisereConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
MisereConsoleUI::setup_players()
{
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN
            );
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
MisereConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;

    std::cout << "\n" << player.get_name() << " ("
              << player.get_symbol()
              << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) ||
           x < 0 || x > 2 || y < 0 || y > 2)
    {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
