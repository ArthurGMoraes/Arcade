/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** core
*/
#include "Core.hpp"
#include "DLLoader.hpp"
#include "../graphical/ncurse/NCurses.hpp"
#include "IGraphic.hpp"
#include <unistd.h>  // pour sleep()
#include <stdexcept>
#include <ncurses.h>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <vector>
#include "IGame.hpp"

namespace fs = std::filesystem;

void Core::loadGraphic(const std::string& path) {
    _graphic.reset(DLLoader<IGraphic>::load(path.c_str(), "createGraphic"));
}

void Core::loadGame(const std::string& path) {
    _game.reset(DLLoader<IGame>::load(path.c_str(), "createGame"));
}

void Core::run() {
    try {
        while (true) {
            IGraphic* graphic;
            IGame* game;

            WINDOW* _window;
            _window = initscr();

            initscr();              // Inicia o ncurses
            cbreak();               // Desabilita o buffering da linha (input imediato)
            noecho();               // Não mostrar os caracteres digitados
            keypad(stdscr, TRUE);   // Habilita a leitura de teclas especiais como KEY_UP, KEY_DOWN


            auto getFilesFromDir = [](const std::string &dirPath) -> std::vector<std::string> {
                std::vector<std::string> files;
                try {
                    for (const auto &entry : fs::directory_iterator(dirPath)) {

                        if (entry.is_regular_file()) {
                            std::string filename = entry.path().filename().string();
                            if (filename.size() >= 3 && filename.substr(filename.size() - 3) == ".so") {
                                files.push_back(filename);
                            }
                        }
                    }
                } catch (const fs::filesystem_error &e) {
                    std::cerr << "Error accessing " << dirPath << ": " << e.what() << std::endl;
                }
                return files;
            };

            std::vector<std::string> menuOptionsLib = getFilesFromDir("lib/");
            std::vector<std::string> menuOptionsGame = getFilesFromDir("gamesSo/");
            int countLib = menuOptionsLib.size();
            int countGame = menuOptionsGame.size();

            int maxOptionLengthLib = 0;
            for (const auto &opt : menuOptionsLib) {
                maxOptionLengthLib = std::max(maxOptionLengthLib, (int)opt.length());
            }

            int maxOptionLengthGame = 0;
            for (const auto &opt : menuOptionsGame) {
                maxOptionLengthGame = std::max(maxOptionLengthGame, (int)opt.length());
            }

            int input;
            input = getch();
            int selected1 = 1;
            int selected2 = 1;
            bool selection = true;

            int altura = 10;
            int largura = 20;
            int y = 5;
            int x1 = 5;
            int x2 = x1 + largura + 5;
            int x3 = x1 + largura + 10;

            while(input != 'q') {
                clear();
                WINDOW *quad1 = newwin(altura, largura, y, x1);
                WINDOW *quad2 = newwin(altura, largura, y, x2);

                box(quad1, 0, 0);
                box(quad2, 0, 0);

                mvwprintw(quad1, 1, 3, "Lib Options");
                for(int i = 0; i < countLib; i++) {
                    mvwprintw(quad1, i + 2, 5, "%s", menuOptionsLib[i].c_str());
                }

                mvwprintw(quad2, 1, 3, "Games");
                for(int i = 0; i < countGame; i++) {
                    mvwprintw(quad2, i + 2, 5, "%s", menuOptionsGame[i].c_str());
                }

                if(selection) {
                    if(selected1 > 0 && selected1 < (countLib + 1)) {
                        mvwchgat(quad1, selected1+1, 5, maxOptionLengthLib, A_STANDOUT, 1, NULL);
                    }
                } else {
                    if(selected2 > 0 && selected2 < (countGame + 1)) {
                        mvwchgat(quad2, selected2+1, 5, maxOptionLengthGame, A_STANDOUT, 1, NULL);
                    }   
                }

                //mvprintw(30, 100, "%i", input);
                refresh();
                wrefresh(quad1);
                wrefresh(quad2);
                input = getch();

                if(selection) {
                    if(input == KEY_DOWN && selected1 < (countLib)) {
                        selected1++;
                    }
                    if(input == KEY_UP && selected1 > 1) {
                        selected1--;
                    }
                    if(input == 10) {
                        selection = false;
                    }
                } else {
                    if(input == KEY_DOWN && selected2 < (countGame)) {
                        selected2++;
                    }
                    if(input == KEY_UP && selected2 > 1) {
                        selected2--;
                    }
                    if(input == 10) {
                        ::clear();
                        // Charger
                        endwin();
                        graphic = DLLoader<IGraphic>::load("lib/" + menuOptionsLib[selected1-1] , "createGraphic");
                        graphic->init();
                        game = DLLoader<IGame>::load("gamesSo/" + menuOptionsGame[selected2 - 1], "createGame");
                        game->init();
                        break;
                    }
                }
            }

            if (input == 'q') {
                endwin();
                break;
            }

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

            while(input != 'e') {
                WINDOW *quad3 = newwin(altura - 5, largura + 10, y, x3);
                box(quad3, 0, 0);

                mvwprintw(quad3, 1, 3, "You lost!");
                int i = 0;
                mvwprintw(quad3, i + 2, 5, "Press R to restart game");
                i++;
                mvwprintw(quad3, i + 2, 5, "Press E to Quit");

                refresh();
                wrefresh(quad3);
                input = getch();

                if(input == 'r') {
                    ::clear();
                    // Charger
                    endwin();
                    graphic = DLLoader<IGraphic>::load("lib/" + menuOptionsLib[selected1-1] , "createGraphic");
                    graphic->init();
                    game = DLLoader<IGame>::load("gamesSo/" + menuOptionsGame[selected2 - 1], "createGame");
                    game->init();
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
                }

                if(input == 'e') {
                    break;
                }
            }
            // Cleanup
            delete game;
            graphic->close();
            delete graphic;

        }

    } catch (const std::exception& e) {
        std::cerr << "Erreur: " << e.what() << std::endl;
        return;
    }
    return;
}