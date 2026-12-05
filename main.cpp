
#include <ncurses.h>
#include <cstdlib>
#include <ctime>

const int RIGHE = 20;
const int COLONNE = 40;

int main() {

    char mappa[RIGHE][COLONNE];

    // Inizializzazione del generatore pseudocasuale
    srand(time(nullptr));

    // Inizializzazione della mappa
    for (int y = 0; y < RIGHE; y++) {
        for (int x = 0; x < COLONNE; x++) {

            // Muri perimetrali
            if (y == 0 || y == RIGHE - 1 ||
                x == 0 || x == COLONNE - 1) {

                mappa[y][x] = '#';

            // Muri interni indistruttibili
            } else if (y % 2 == 0 && x % 2 == 0) {

                mappa[y][x] = '#';

            // Zona iniziale protetta
            } else if (y <= 3 && x <= 3) {

                mappa[y][x] = ' ';

            // Muri distruttibili
            } else if (rand() % 100 < 25) {

                mappa[y][x] = '+';

            // Spazi liberi
            } else {

                mappa[y][x] = ' ';
            }
        }
    }

    // Inizializzazione di ncurses
    initscr();
    curs_set(0);

    // Visualizzazione della mappa
    for (int y = 0; y < RIGHE; y++) {
        for (int x = 0; x < COLONNE; x++) {

            mvaddch(y, x, mappa[y][x]);

        }
    }

    refresh();
    getch();
    endwin();

    return 0;
}
