#include "NCurses.hpp"
#include <stdexcept>
#include <ncurses.h>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <vector>
#include "../../core/DLLoader.hpp"
#include "../../core/IGame.hpp"
#include "../../core/IGraphic.hpp"
#include <unistd.h>  // pour sleep()
#include <iostream>

using namespace std;
namespace fs = std::filesystem;

NCurses::NCurses() : 
    _window(nullptr), 
    _isInitialized(false) 
{}

NCurses::~NCurses() {
    if (_isInitialized) close();
}

void NCurses::init() {
  
       _window = initscr();
    if (!_window) throw std::runtime_error("NCurses init failed");
    
    start_color(); // Active les couleurs
    curs_set(0);   // Cache le curseur
    nodelay(stdscr, TRUE); // Mode non-bloquant
    keypad(stdscr, TRUE);  // Active les touches spéciales
    noecho();      // Désactive l'écho
    cbreak();
    timeout(100);  // Délai d'attente en ms
    
    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);

    start_color();
    init_pair(1, COLOR_BLUE, COLOR_BLACK);  // 'W' → Bleu
    init_pair(2, COLOR_RED, COLOR_BLACK);   // 'O' → Rouge
    init_pair(3, COLOR_GREEN, COLOR_BLACK); // 'H' → Vert
    init_pair(4, COLOR_YELLOW, COLOR_BLACK);// 'S' → Jaune
    init_pair(5, COLOR_BLACK, COLOR_BLACK);

    _isInitialized = true;
  
  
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
    std::vector<std::string> menuOptionsGame = getFilesFromDir("games/");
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

        mvprintw(30, 100, "%i", input);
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
                // load selected game

                IGraphic* graphic = DLLoader<IGraphic>::load("./lib/libncurse.so", "createGraphic");
                graphic->init();
                // Après graphic->init()

                // Charger Snake
                IGame* game = DLLoader<IGame>::load("./games/libsnake.so", "createGame");
                game->init();

                // Boucle de test
                while (!game->isOver()) {
                    InputEvent event;
                    if (graphic->pollEvent(event)) {
                        game->handleInput(event.key);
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

                mvprintw(3, 20, "You have selected option: %s - %s", menuOptionsLib[selected1-1].c_str(), menuOptionsGame[selected2-1].c_str());
			    mvprintw(5, 30, "Press any key to return...");
                getch();
            }
        }
    }
    endwin();
}

// Fermeture propre
void NCurses::close() {
    if (_window) {
        printf("\033[?1003l\n");
        fflush(stdout);
        endwin();
        _window = nullptr;
    }
    _isInitialized = false;
}

// Récupération des événements
bool NCurses::pollEvent(InputEvent& event) {
    MEVENT ev;
    int ch = getch();
    if (ch == ERR) {
        event.pressed = false;
        return false;
    }

    // Conversion spéciale pour les touches directionnelles
    switch(ch) {
        case KEY_UP:     event.key = InputEvent::UP; break;
        case KEY_DOWN:   event.key = InputEvent::DOWN; break;
        case KEY_LEFT:   event.key = InputEvent::LEFT; break;
        case KEY_RIGHT:  event.key = InputEvent::RIGHT; break;
        case KEY_MOUSE:  
            if(getmouse(&ev) == OK) {
                if(ev.bstate & BUTTON1_CLICKED) {  
                    event.key = InputEvent::BUTTON1;
                    event.x = ev.x;
                    event.y = ev.y;
                }
            }
            break;
        case 27:         event.key = InputEvent::ESCAPE; break;
        case ' ':        event.key = InputEvent::SPACE; break;
        default:
            if (ch == 27) { // Gestion des séquences escape (pour certains terminaux)
                nodelay(stdscr, TRUE);
                int next = getch();
                if (next == ERR) event.key = InputEvent::ESCAPE;
                nodelay(stdscr, FALSE);
            }
            else {
                event.key = InputEvent::UNKNOWN;
            }
    }
    
    event.pressed = true;
    return true;
}

// Dessin d'un caractère
void NCurses::draw(int x, int y, char c) {
    if (!_isInitialized) return;

    // Gestion des couleurs
    switch(c) {
        case '#': attron(COLOR_PAIR(1)); break;
        case 'O': attron(COLOR_PAIR(2)); break;
        case '+': attron(COLOR_PAIR(3)); break;
        case '*': attron(COLOR_PAIR(4)); break;
        case '"': attron(COLOR_PAIR(4)); break;
        case '0': attron(COLOR_PAIR(5)); break;
        case 'X': attron(COLOR_PAIR(2)); break;
        case '1': attron(COLOR_PAIR(3)); break;
        case '2': attron(COLOR_PAIR(4)); break;
        case '3': attron(COLOR_PAIR(2)); break;
        case '4': attron(COLOR_PAIR(2)); break;
    }

    mvaddch(y, x, c); // NCurses utilise (y, x) → inversion ici
    attroff(COLOR_PAIR(1)); // Réinitialisation
}

// Rafraîchissement de l'écran
void NCurses::display() {
    if (_isInitialized) refresh();
}

// Nettoyage de l'écran
void NCurses::clear() {
    if (_isInitialized) ::clear();
}

// Fonction factory pour le chargement dynamique
extern "C" {
    IGraphic* createGraphic() {
        return new NCurses();
    }
}