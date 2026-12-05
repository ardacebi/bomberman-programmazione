
#include <ncurses.h>
#include <cstdlib>
#include <ctime>
#include "Player.hpp"

const int RIGHE = 20;
const int COLONNE = 40;

int main() {

    Player giocatore;

    char mappa[RIGHE][COLONNE];

    srand(time(nullptr));

    // Inizializzazione della mappa
    for (int y = 0; y < RIGHE; y++) {
        for (int x = 0; x < COLONNE; x++) {

            if (y == 0 || y == RIGHE - 1 ||
                x == 0 || x == COLONNE - 1) {

                mappa[y][x] = '#';

            } else if (y % 2 == 0 && x % 2 == 0) {

                mappa[y][x] = '#';

            } else if (y <= 3 && x <= 3) {

                mappa[y][x] = ' ';

            } else if (rand() % 100 < 25) {

                mappa[y][x] = '+';

            } else {

                mappa[y][x] = ' ';
            }
        }
    }

    // Inizializzazione ncurses
    initscr();
    curs_set(0);
    cbreak();
    noecho();
    keypad(stdscr, true);

    bool inGioco = true;

    // Game loop
    while (inGioco) {

        // Disegna la mappa
        for (int y = 0; y < RIGHE; y++) {
            for (int x = 0; x < COLONNE; x++) {

                mvaddch(y, x, mappa[y][x]);

            }
        }

        // Disegna il giocatore
        mvaddch(giocatore.getY(), giocatore.getX(), '@');

        refresh();

        // Leggi il tasto
        int tasto = getch();

        int dx = 0;
        int dy = 0;

        switch (tasto) {

            case KEY_UP:
                dy = -1;
                break;

            case KEY_DOWN:
                dy = 1;
                break;

            case KEY_LEFT:
                dx = -1;
                break;

            case KEY_RIGHT:
                dx = 1;
                break;

            case 'q':
                inGioco = false;
                break;
        }

        // Calcola la posizione futura
        int nuovaX = giocatore.getX() + dx;
        int nuovaY = giocatore.getY() + dy;

        // Controlla i limiti e le collisioni
        if (inGioco &&
            nuovaX >= 0 && nuovaX < COLONNE &&
            nuovaY >= 0 && nuovaY < RIGHE &&
            mappa[nuovaY][nuovaX] == ' ') {

            giocatore.muovi(dx, dy);
        }
    }

    endwin();

    return 0;
}
