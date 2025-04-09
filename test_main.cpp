#include "core/DLLoader.hpp"
#include "core/IGame.hpp"
#include "core/IGraphic.hpp"
#include <unistd.h>  // pour sleep()
#include <iostream>

int main() {
    try {
        // Charger NCurses
        IGraphic* graphic = DLLoader<IGraphic>::load("./lib/libncurse.so", "createGraphic");
        graphic->init();
        // Après graphic->init()

        // Charger Snake
        IGame* game = DLLoader<IGame>::load("./lib/libminesweeper.so", "createGame");
        game->init();

        // Boucle de test
        while (!game->isOver()) {
            InputEvent event;
            if (graphic->pollEvent(event)) {
                game->handleInput(event);
            }
            game->update();
            graphic->clear();
            game->render(graphic);
            graphic->display();  // Rafraîchissement NCurses
            usleep(100000);  // ~10 FPS
        }

        // Cleanup
        delete game;
        graphic->close();
        delete graphic;
    } catch (const std::exception& e) {
        std::cerr << "Erreur: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}