#pragma once
#include <array>
#include "Types.hpp"

class Game {
public:
    static constexpr int SIZE = 4;

    Game();
    void restart();
    void handleAction(Action action);
    int getTile(int row, int col) const;
    bool isSolved() const;

    int getCursorRow() const { return cursorRow_; };
    int getCursorCol() const { return cursorCol_; };

    SelectionState getSelectionState() const { return selectionState_; };

private:
    SelectionState selectionState_ = SelectionState::None;
    int cursorRow_ = 0;
    int cursorCol_ = 0;
    std::array<std::array<int, SIZE>, SIZE> board_ = {{
        {1,  2,  3,  4},
        {5,  6,  7,  8},
        {9,  10, 11, 12},
        {13, 14, 0,  15}
    }};
    
    
    void handleNavigation(Action action);
    void handleSelected(Action action);

    void selectTile();
    void diselectTile();
    void updatePos(int dRow, int dCol);
    void shiftTile(int dRow, int dCol);
    void createMap();
};
