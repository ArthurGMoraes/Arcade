#include "NCurses.hpp"
#include <stdexcept>

NCurses::NCurses() : 
    _window(nullptr), 
    _isInitialized(false) 
{}

NCurses::~NCurses() {
    if (_isInitialized) close();
}

// Initialisation de NCurses
void NCurses::init() {
    _window = initscr();
    if (!_window) throw std::runtime_error("NCurses init failed");
    
    start_color(); // Active les couleurs
    curs_set(0);   // Cache le curseur
    nodelay(stdscr, TRUE); // Mode non-bloquant
    keypad(stdscr, TRUE);  // Active les touches spéciales
    noecho();      // Désactive l'écho
    timeout(100);  // Délai d'attente en ms
    
    // Initialise les couleurs (optionnel)
    init_pair(1, COLOR_RED, COLOR_BLACK);
    _isInitialized = true;
}

// Fermeture propre
void NCurses::close() {
    if (_window) {
        endwin();
        _window = nullptr;
    }
    _isInitialized = false;
}

// Récupération des événements
bool NCurses::pollEvent(InputEvent& event) {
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
    mvaddch(y, x, c);  // Attention : NCurses utilise (y, x) !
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