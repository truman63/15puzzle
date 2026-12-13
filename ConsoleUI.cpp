#include "ConsoleUI.hpp"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cstring>
#include <csignal>
#include <cstdlib>

#ifdef _WIN32
    #include <conio.h>
    DWORD ConsoleUI::origOutMode_ = 0;
    DWORD ConsoleUI::origInMode_ = 0;

    BOOL WINAPI ConsoleUI::consoleHandler(DWORD signal) {
        if (signal == CTRL_C_EVENT || signal == CTRL_CLOSE_EVENT) {
            restoreTerminal();
            std::_Exit(0);
        }
        return FALSE;
    }
#else
    #include <unistd.h>
    #include <sys/ioctl.h>
    termios ConsoleUI::origTermios_{};

    void ConsoleUI::signalHandler(int) {
        restoreTerminal();
        std::_Exit(0);
    }
#endif

void ConsoleUI::restoreTerminal() {
    std::cout << "\033[?25h\033[?1049l" << std::flush;

#ifdef _WIN32
    SetConsoleMode(GetStdHandle(STD_OUTPUT_HANDLE), origOutMode_);
    SetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), origInMode_);
#else
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &origTermios_);
#endif
}

ConsoleUI::ConsoleUI() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);

    GetConsoleMode(hOut, &origOutMode_);
    GetConsoleMode(hIn, &origInMode_);

    SetConsoleMode(hOut, origOutMode_ | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    // Оставляем ENABLE_PROCESSED_INPUT, чтобы Windows перехватывала Ctrl+C как событие
    SetConsoleMode(hIn, (origInMode_ & ~(ENABLE_ECHO_INPUT | ENABLE_LINE_INPUT)) | ENABLE_PROCESSED_INPUT);

    SetConsoleCtrlHandler(consoleHandler, TRUE);
#else
    tcgetattr(STDIN_FILENO, &origTermios_);
    termios raw = origTermios_;
    raw.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);

    std::signal(SIGINT, signalHandler);
    std::signal(SIGTERM, signalHandler);
#endif

    updateSize();
    std::cout << "\033[?1049h\033[?25l" << std::flush;
}

ConsoleUI::~ConsoleUI() {
    restoreTerminal();
}

void ConsoleUI::clear() const
{
    std::cout << "\033[2J\033[H" << std::flush;
}

void ConsoleUI::render(const Game &game) const
{
    clear();

    for (int r = 0; r < height_; ++r)
    {
        for (int c = 0; c < width_; ++c)
        {
            if (r == 0 || r == height_ - 1 || c <= 1 || c >= width_ - 2)
            {
                std::cout << "█";
            }
            else
            {
                std::cout << " ";
            }
        }
        if (r < height_ - 1)
            std::cout << "\n";
    }

    const int tileH = 3;
    const int tileW = 6;
    const int gapH = 1;
    const int gapW = 2;

    const int totalH = Game::SIZE * tileH + (Game::SIZE - 1) * gapH;
    const int totalW = Game::SIZE * tileW + (Game::SIZE - 1) * gapW;

    const int startR = std::max(2, (height_ - totalH) / 2 + 1);
    const int startC = std::max(3, (width_ - totalW) / 2 + 1);

    for (int r = 0; r < Game::SIZE; ++r)
    {
        for (int c = 0; c < Game::SIZE; ++c)
        {
            int val = game.getTile(r, c);
            int top = startR + r * (tileH + gapH);
            int left = startC + c * (tileW + gapW);

            bool isCursor = (r == game.getCursorRow() && c == game.getCursorCol());
            bool isSelected = isCursor && (game.getSelectionState() == SelectionState::Selected);

            const char *style = "\033[7m";
            if (isSelected)
            {
                style = "\033[42;30m";
            }
            else if (isCursor)
            {
                style = "\033[46;30m";
            }

            for (int dy = 0; dy < tileH; ++dy)
            {
                std::cout << "\033[" << (top + dy) << ";" << left << "H";

                if (val == 0 && !isCursor)
                {
                    std::cout << std::string(tileW, ' ');
                }
                else if (dy == tileH / 2)
                {
                    std::cout << style;
                    if (val == 0)
                    {
                        std::cout << std::string(tileW, ' ');
                    }
                    else
                    {
                        std::cout << std::setw(tileW / 2 + 1) << val
                                  << std::string(tileW - (tileW / 2 + 1), ' ');
                    }
                    std::cout << "\033[0m";
                }
                else
                {
                    std::cout << style << std::string(tileW, ' ') << "\033[0m";
                }
            }
        }
    }

    int hintRow = startR + totalH + 2;
    if (hintRow < height_ - 1)
    {
        if (game.isSolved())
        {
            std::string winMsg = " ПОБЕДА! R — заново | Esc — выход ";
            int winCol = std::max(3, (width_ - static_cast<int>(winMsg.size()) / 2) / 2);
            std::cout << "\033[" << hintRow << ";" << winCol << "H"
                      << "\033[42;30m" << winMsg << "\033[0m";
        }
        else
        {
            std::string status = (game.getSelectionState() == SelectionState::Selected)
                                     ? "[КУБИК ВЫБРАН] WASD — сдвинуть | Enter — отмена | R — рестарт | Esc — выход"
                                     : "[НАВИГАЦИЯ]    WASD — курсор   | Enter — выбор  | R — рестарт | Esc — выход";

            int hintCol = std::max(3, (width_ - static_cast<int>(status.size()) / 2) / 2);
            std::cout << "\033[" << hintRow << ";" << hintCol << "H" << status;
        }
    }

    std::cout << std::flush;
}

void ConsoleUI::updateSize()
{
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi))
    {
        int cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        int rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
        if (cols > 0 && rows > 0)
        {
            width_ = cols;
            height_ = rows;
        }
    }
#else
    winsize w{};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0 && w.ws_col > 0 && w.ws_row > 0)
    {
        width_ = w.ws_col;
        height_ = w.ws_row;
    }
#endif
}

Action ConsoleUI::readAction() const
{
#ifdef _WIN32
    int ch = _getch();

    if (ch == 27)
        return Action::Quit;
    if (ch == '\r' || ch == '\n')
        return Action::Select;

    if (ch == 0 || ch == 224)
    {
        int arrow = _getch();
        switch (arrow)
        {
        case 72:
            return Action::MoveUp;
        case 80:
            return Action::MoveDown;
        case 75:
            return Action::MoveLeft;
        case 77:
            return Action::MoveRight;
        default:
            return Action::None;
        }
    }

    switch (ch)
    {
    case 'w':
    case 'W':
        return Action::MoveUp;
    case 's':
    case 'S':
        return Action::MoveDown;
    case 'a':
    case 'A':
        return Action::MoveLeft;
    case 'd':
    case 'D':
        return Action::MoveRight;
    case 'r':
    case 'R':
        return Action::Restart;
    }

    return Action::None;
#else
    char buf[8] = {0};
    ssize_t n = read(STDIN_FILENO, buf, sizeof(buf) - 1);

    if (n <= 0)
        return Action::None;

    if (n == 1 && buf[0] == 27)
        return Action::Quit;

    if (n == 1 && (buf[0] == '\n' || buf[0] == '\r'))
        return Action::Select;

    if (n == 1)
    {
        switch (buf[0])
        {
        case 'w':
        case 'W':
            return Action::MoveUp;
        case 's':
        case 'S':
            return Action::MoveDown;
        case 'a':
        case 'A':
            return Action::MoveLeft;
        case 'd':
        case 'D':
            return Action::MoveRight;
        case 'r':
        case 'R':
            return Action::Restart;
        }
    }

    if (n == 2)
    {
        if (std::strncmp(buf, "ц", 2) == 0 || std::strncmp(buf, "Ц", 2) == 0)
            return Action::MoveUp;
        if (std::strncmp(buf, "ы", 2) == 0 || std::strncmp(buf, "Ы", 2) == 0)
            return Action::MoveDown;
        if (std::strncmp(buf, "ф", 2) == 0 || std::strncmp(buf, "Ф", 2) == 0)
            return Action::MoveLeft;
        if (std::strncmp(buf, "в", 2) == 0 || std::strncmp(buf, "В", 2) == 0)
            return Action::MoveRight;
        if (std::strncmp(buf, "к", 2) == 0 || std::strncmp(buf, "К", 2) == 0)
            return Action::Restart;
    }

    if (n == 3 && buf[0] == 27 && buf[1] == '[')
    {
        switch (buf[2])
        {
        case 'A':
            return Action::MoveUp;
        case 'B':
            return Action::MoveDown;
        case 'D':
            return Action::MoveLeft;
        case 'C':
            return Action::MoveRight;
        }
    }

    return Action::None;
#endif
}
