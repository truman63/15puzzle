#include "Game.hpp"
#include <utility>
#include <random>

Game::Game()
{
    restart();
}

void Game::restart()
{
    createMap();
    cursorRow_ = 0;
    cursorCol_ = 0;
}

void Game::createMap()
{
    board_ = {{
        {1,  2,  3,  4},
        {5,  6,  7,  8},
        {9,  10, 11, 12},
        {13, 14, 15, 0}
    }};

    int emptyRow = 3;
    int emptyCol = 3;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 3);

    const int dRow[4] = {-1, 1, 0, 0};
    const int dCol[4] = {0, 0, -1, 1};

    int moved = 0;
    while (moved < 150)
    {
        int dir = dist(gen);
        int nr = emptyRow + dRow[dir];
        int nc = emptyCol + dCol[dir];

        if (nr >= 0 && nr < SIZE && nc >= 0 && nc < SIZE)
        {
            std::swap(board_[emptyRow][emptyCol], board_[nr][nc]);
            emptyRow = nr;
            emptyCol = nc;
            ++moved;
        }
    }
}

int Game::getTile(int row, int col) const
{
    return board_[row][col];
}

void Game::swapTile()
{
    if (board_[cursorRow_][cursorCol_] == 0)
    {
        return;
    }

    const int dRow[4] = {-1, 1, 0, 0};
    const int dCol[4] = {0, 0, -1, 1};

    for (int i = 0; i < 4; ++i)
    {
        int nr = cursorRow_ + dRow[i];
        int nc = cursorCol_ + dCol[i];

        if (nr >= 0 && nr < SIZE && nc >= 0 && nc < SIZE && board_[nr][nc] == 0)
        {
            std::swap(board_[cursorRow_][cursorCol_], board_[nr][nc]);
            // cursorRow_ = nr;
            // cursorCol_ = nc;
            return;
        }
    }
}


void Game::handleAction(Action action)
{
    if (action == Action::Restart)
    {
        restart();
        return;
    }
    if (action == Action::None || action == Action::Quit || isSolved())
    {
        return;
    }

    handleNavigation(action);
}

void Game::handleNavigation(Action action)
{
    switch (action)
    {
    case Action::MoveDown:
        updatePos(1, 0);
        break;
    case Action::MoveUp:
        updatePos(-1, 0);
        break;
    case Action::MoveLeft:
        updatePos(0, -1);
        break;
    case Action::MoveRight:
        updatePos(0, 1);
        break;
    case Action::Swap:
        swapTile();
        break;
    default:
        break;
    }
}

void Game::updatePos(int dRow, int dCol)
{
    int newPosRow = cursorRow_ + dRow;
    int newPosCol = cursorCol_ + dCol;

    if (newPosRow >= 0 && newPosRow < Game::SIZE &&
        newPosCol >= 0 && newPosCol < Game::SIZE)
    {
        cursorRow_ = newPosRow;
        cursorCol_ = newPosCol;
    }
}


bool Game::isSolved() const
{
    int expected = 1;
    for (int r = 0; r < SIZE; ++r)
    {
        for (int c = 0; c < SIZE; ++c)
        {
            if (r == SIZE - 1 && c == SIZE - 1)
            {
                return board_[r][c] == 0;
            }

            if (board_[r][c] != expected)
            {
                return false;
            }
            ++expected;
        }
    }
    return true;
}