/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** core
*/
#include "Core.hpp"
#include "DLLoader.hpp"
#include "../graphical/ncurse/NCurses.hpp"

void Core::loadGraphic(const std::string& path) {
    _graphic.reset(DLLoader<IGraphic>::load(path.c_str(), "createGraphic"));
}

void Core::loadGame(const std::string& path) {
    _game.reset(DLLoader<IGame>::load(path.c_str(), "createGame"));
}

void Core::run() {
    while (true) {
        _graphic->init();
        InputEvent event;
        if (_graphic->pollEvent(event)) {
            if (event.key == 27) break;  // Échap
            _game->handleInput(event.key);
        }
        //_game->update();
        _graphic->clear();
        // Dessiner le jeu ici (ex: _game->render(_graphic))
    }
}