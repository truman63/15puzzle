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

private:
#ifdef _WIN32
    static DWORD origOutMode_;
    static DWORD origInMode_;
    static BOOL WINAPI consoleHandler(DWORD signal);
#else
    static termios origTermios_;
    static void signalHandler(int signum);
#endif
    int width_ = 80;
    int height_ = 24;

    void updateSize();
    static void restoreTerminal();
};