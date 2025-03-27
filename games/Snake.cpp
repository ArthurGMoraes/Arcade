/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** snake
*/

#include "Snake.hpp"

Snake::Snake() : _score(0) {}

void Snake::init() { /* Initialiser le plateau */ }

void Snake::update() {
    if (isOver()) return;
    // Logique du serpent
    _score += 10;
}

void Snake::handleInput(int key) {
    // Ex: if (key == KEY_UP) changer direction
}

// ... autres méthodes

extern "C" IGame* createGame() { return new Snake(); }