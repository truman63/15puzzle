#pragma once
#include "Game.hpp"
#include "Types.hpp"

#ifdef _WIN32
    #include <windows.h>
#else
    #include <termios.h>
#endif

class ConsoleUI {
public:
    ConsoleUI();
    ~ConsoleUI();

    void render(const Game& game) const;
    void clear() const;
    Action readAction() const;

    int getWidth() const;
    int getHeight() const;
    void log() const;

private:
#ifdef _WIN32
    DWORD origOutMode_ = 0;
    DWORD origInMode_ = 0;
#else
    termios origTermios_{};
#endif
    int width_ = 80;
    int height_ = 24;

    void updateSize();
};
