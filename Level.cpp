#include "Level.hpp"
#include <cstdlib>
#include <ncurses.h>

// genera la stanza con muri solidi, zona iniziale libera e muri distruttibili
Level::Level(int num) {
    numero = num;

    int probabilita = 11 + (numero - 1) * 2;

    for (int y = 0; y < RIGHE; y++) {
        for (int x = 0; x < COLONNE; x++) {
            if (y == 0 || y == RIGHE - 1 ||
                x == 0 || x == COLONNE - 1 ||
                (y % 2 == 0 && x % 2 == 0)) {
                mappa[y][x] = '#';
            } else if (y <= 3 && x <= 3) {
                mappa[y][x] = ' ';
            } else if (rand() % 100 < probabilita) {
                mappa[y][x] = '+';
            } else {
                mappa[y][x] = ' ';
            }
        }
    }
}

int Level::getNumero() const {
    return numero;
}

bool Level::isDentro(int x, int y) const {
    return x >= 0 && x < COLONNE && y >= 0 && y < RIGHE;
}

void Level::setCella(int x, int y, char c) {
    if (isDentro(x, y)) {
        mappa[y][x] = c;
    }
}

bool Level::isLibera(int x, int y) const {
    return isDentro(x, y) && (mappa[y][x] == ' ' || mappa[y][x] == 'P');
}

bool Level::isDistruttibile(int x, int y) const {
    return isDentro(x, y) && mappa[y][x] == '+';
}

// 30% di probabilita di lasciare un item P dopo un muro rotto o un nemico sconfitto
bool Level::generaItemCasuale(int x, int y) {
    if (isDentro(x, y) && rand() % 100 < 30) {
        mappa[y][x] = 'P';
        return true;
    }
    return false;
}

// se nella cella c'e un item P lo raccoglie e restituisce 5 o 10 secondi di bonus
int Level::raccogliItem(int x, int y) {
    if (isDentro(x, y) && mappa[y][x] == 'P') {
        mappa[y][x] = ' ';
        if (rand() % 2 == 0) {
            return 5;
        } else {
            return 10;
        }
    }
    return 0;
}

void Level::disegna() const {
    for (int y = 0; y < RIGHE; y++) {
        for (int x = 0; x < COLONNE; x++) {
            char c = mappa[y][x];
            int col = 0;

            if (c == '#') {
                col = 1;
            } else if (c == '+') {
                col = 2;
            } else if (c == 'P') {
                col = 3;
            }

            attron(COLOR_PAIR(col));
            mvaddch(y, x, c);
            attroff(COLOR_PAIR(col));
        }
    }
}
