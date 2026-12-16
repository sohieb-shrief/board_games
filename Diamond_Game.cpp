
#include "Diamond_Game.h"
#include <iostream>
#include <limits>
#include <cstdlib>

// Constructor
DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, BLANK)
{
}

// Check whether a cell belongs to the diamond
bool DiamondBoard::is_playable(int x, int y) const
{
    if (!in_bounds(x, y))
        return false;

    return abs(x - 2) + abs(y - 2) <= 2;
}

// Update the board
bool DiamondBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!is_playable(x, y))
        return false;

    if (board[x][y] != BLANK)
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[x][y] = symbol;
    n_moves++;

    return true;
}

// Check winning condition
bool DiamondBoard::is_win(const bgf::Player<char>& player) const
{
    char symbol = player.get_symbol();

    const int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    struct WinningLine
    {
        int direction;
        std::vector<std::pair<int, int>> cells;
    };

    std::vector<WinningLine> lines;

    // Find all lines of 3 and 4 marks
    for (int d = 0; d < 4; d++)
    {
        int dx = directions[d][0];
        int dy = directions[d][1];

        for (int length = 3; length <= 4; length++)
        {
            for (int i = 0; i < 5; i++)
            {
                for (int j = 0; j < 5; j++)
                {
                    std::vector<std::pair<int, int>> cells;
                    bool valid = true;

                    for (int k = 0; k < length; k++)
                    {
                        int x = i + k * dx;
                        int y = j + k * dy;

                        if (!is_playable(x, y) ||
                            board[x][y] != symbol)
                        {
                            valid = false;
                            break;
                        }

                        cells.push_back({x, y});
                    }

                    if (valid)
                        lines.push_back({d, cells});
                }
            }
        }
    }

    // Check for a line of 3 and a line of 4
    // in different directions sharing one cell
    for (const auto& line3 : lines)
    {
        if (line3.cells.size() != 3)
            continue;

        for (const auto& line4 : lines)
        {
            if (line4.cells.size() != 4)
                continue;

            if (line3.direction == line4.direction)
                continue;

            int common_cells = 0;

            for (const auto& cell1 : line3.cells)
            {
                for (const auto& cell2 : line4.cells)
                {
                    if (cell1 == cell2)
                        common_cells++;
                }
            }

            if (common_cells == 1)
                return true;
        }
    }

    return false;
}

// Check draw
bool DiamondBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 13;
}

// Undo a move
bool DiamondBoard::undo_move(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!is_playable(x, y))
        return false;

    if (board[x][y] != move.get_symbol())
        return false;

    board[x][y] = BLANK;
    n_moves--;

    return true;
}

// Clone board
std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const
{
    return std::make_unique<DiamondBoard>(*this);
}

// Get all valid moves
std::vector<bgf::Move<char>>
DiamondBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (is_playable(i, j) && board[i][j] == BLANK)
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

// Console UI Constructor
DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

// Setup players
std::array<std::shared_ptr<bgf::Player<char>>, 2>
DiamondConsoleUI::setup_players()
{
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );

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

// Get human move
std::optional<bgf::Move<char>>
DiamondConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;

    std::cout << "\n" << player.get_name() << " ("
              << player.get_symbol()
              << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) ||
           x < 0 || x > 4 || y < 0 || y > 4)
    {
        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        std::cout << "Invalid input. Enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}


void DiamondConsoleUI::display_board_matrix(
    const std::vector<std::vector<char>>& matrix) const
{
    std::cout << "\n";

    for (int i = 0; i < 5; i++)
    {
        int spaces = abs(i - 2) * 4;

        std::cout << std::string(spaces, ' ');

        int start = abs(i - 2);
        int end = 4 - start;

        for (int j = start; j <= end; j++)
        {
            std::cout << "| " << matrix[i][j] << " ";
        }

        std::cout << "|\n";
    }

    std::cout << "\n";
}
