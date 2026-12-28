/*
** EPITECH PROJECT, 2025
** MyGKrellm
** File description:
** NWrapper
*/

#include "NWrapper.hpp"

NWrapper::NWrapper()
{
}

NWrapper::~NWrapper()
{
    end();
}

void NWrapper::init()
{
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    timeout(100);
}

void NWrapper::end()
{
    endwin();
}

void NWrapper::refresh(WINDOW *w)
{
    wnoutrefresh(w);
}

void NWrapper::print(WINDOW *w, int y, int x, std::string str)
{
    mvwprintw(w, y, x, "%s", str.c_str());
}

void NWrapper::createBox(WINDOW *w)
{
    box(w, 0, 0);
}

void NWrapper::clear(WINDOW *w)
{
    wclear(w);
}

WINDOW* NWrapper::createWindow(int height, int width, int starty, int startx)
{
    return newwin(height, width, starty, startx);
}

void NWrapper::destroyWindow(WINDOW* w)
{
    delwin(w);
}

void NWrapper::resize(WINDOW* w, int height, int width)
{
    wresize(w, height, width);
}

void NWrapper::update()
{
    doupdate();
}
