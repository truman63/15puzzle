#pragma once
#include "Game.hpp"
#include <termios.h>
#include "Types.hpp"

class ConsoleUI
{
public:
    ConsoleUI();
    ~ConsoleUI();

    int getWidth() const;
    int getHeight() const;

    void log() const;
    void render(const Game &game) const;
    
    Action readAction() const;

private:
    termios origTermios_;
    int width_;
    int height_;

    void clear() const;
    void updateSize();
};
