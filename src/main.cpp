/*
** EPITECH PROJECT, 2025
** MyGKrellm
** File description:
** main
*/

#include "graphical/ncurses/NCurses.hpp"
#include "graphical/SFML.hpp"
#include <memory>
#include <string>

Krell::DisplayType selectLib(std::string nameLib)
{
    if (nameLib == "NCURSES")
        return Krell::DisplayType::NCURSES;
    else if (nameLib == "SFML")
        return Krell::DisplayType::SFML;
    else
        return Krell::DisplayType::ERROR;
}

int main(int ac, char **av)
{
    std::unique_ptr<Krell::IDisplay> display;
    Krell::DisplayType lib;
    Krell::DisplayType nextLib;

    if (ac != 2) {
        std::cerr << "MyGKrellm : bad arguments" << std::endl;
        return 84;
    }

    lib = selectLib(av[1]);
    while (true) {
        if (lib ==  Krell::DisplayType::NCURSES)
            display = std::make_unique<Krell::NCurses>();
        else if (lib ==  Krell::DisplayType::SFML)
            display = std::make_unique<Krell::SFML>();
        else if (lib ==  Krell::DisplayType::ERROR) {
            std::cerr << "MyGKrellm : Lib not supported" << std::endl;
            return 84;
        }

        nextLib = display->run();

        if (nextLib == Krell::DisplayType::ERROR)
                break;
        lib = nextLib;
    }

    return 0;
}
