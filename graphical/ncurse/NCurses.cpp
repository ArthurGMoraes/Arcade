/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** ncurses
*/

#include "NCurses.hpp"
#include <ncurses.h>

void NCurses::init() { initscr(); cbreak(); noecho(); keypad(stdscr, TRUE); }

void NCurses::close() { endwin(); }

bool NCurses::pollEvent(InputEvent &event) {
    event.key = getch();
    event.pressed = (event.key != ERR);
    return event.pressed;
}

void NCurses::draw(int x, int y, char c) { mvaddch(y, x, c); }

void NCurses::clear() { ::clear(); }

extern "C" IGraphic* createGraphic() { return new NCurses(); }