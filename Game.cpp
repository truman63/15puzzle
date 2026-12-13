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
    selectionState_ = SelectionState::None;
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

void Game::selectTile()
{
    if (board_[cursorRow_][cursorCol_] == 0)
    {
        return;
    }

    if ((cursorRow_ - 1 >= 0 && board_[cursorRow_ - 1][cursorCol_] == 0) ||
        (cursorRow_ + 1 < SIZE && board_[cursorRow_ + 1][cursorCol_] == 0) ||
        (cursorCol_ - 1 >= 0 && board_[cursorRow_][cursorCol_ - 1] == 0) ||
        (cursorCol_ + 1 < SIZE && board_[cursorRow_][cursorCol_ + 1] == 0))
    {
        selectionState_ = SelectionState::Selected;
    }
}

void Game::deselectTile()
{
    selectionState_ = SelectionState::None;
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

    if (selectionState_ == SelectionState::None)
    {
        handleNavigation(action);
    }
    else if (selectionState_ == SelectionState::Selected)
    {
        handleSelected(action);
    }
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
    case Action::Select:
        selectTile();
        break;
    default:
        break;
    }
}

void Game::handleSelected(Action action)
{
    switch (action)
    {
    case Action::MoveDown:
        shiftTile(1, 0);
        break;
    case Action::MoveUp:
        shiftTile(-1, 0);
        break;
    case Action::MoveLeft:
        shiftTile(0, -1);
        break;
    case Action::MoveRight:
        shiftTile(0, 1);
        break;
    case Action::Select:
        deselectTile();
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

void Game::shiftTile(int dRow, int dCol)
{
    int newPosRow = cursorRow_ + dRow;
    int newPosCol = cursorCol_ + dCol;

    if (newPosRow >= 0 && newPosRow < Game::SIZE &&
        newPosCol >= 0 && newPosCol < Game::SIZE)
    {
        if (board_[newPosRow][newPosCol] != 0)
            return;

        std::swap(board_[cursorRow_][cursorCol_], board_[newPosRow][newPosCol]);
        cursorRow_ = newPosRow;
        cursorCol_ = newPosCol;

        deselectTile();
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