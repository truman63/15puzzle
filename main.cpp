#include "Game.hpp"
#include "ConsoleUI.hpp"
#include <iostream>

int main()
{
    Game game;
    ConsoleUI ui;

    ui.render(game);


    while (true)
    {
        Action action = ui.readAction();

        if (action == Action::Quit) {
            break;
        }

        if (action != Action::None) {
            game.handleAction(action);
            ui.render(game);
        }
    }
    

    return 0;
}
