#include <ncurses.h>
#include <cstdlib>
#include <ctime>
#include "Player.hpp"
#include "LevelList.hpp"
#include "Menu.hpp"

void giocaPartita(Menu& menu) {
    Player giocatore;
    LevelList livelli(5);
    time_t fineBonus = 0;
    bool inGioco = true;

    while (inGioco && !livelli.isVuota()) {
        Level* stanza = livelli.getCorrente();

        clear();
        stanza->disegna();

        attron(COLOR_PAIR(4));
        mvaddch(giocatore.getY(), giocatore.getX(), '@');
        attroff(COLOR_PAIR(4));

        mvprintw(RIGHE, 0, "Livello %d | Stanze %d | Vite %d | Punti %d",
                 stanza->getNumero(), livelli.getConteggio(),
                 giocatore.getVite(), giocatore.getPunteggio());
        if (time(0) < fineBonus) {
            mvprintw(RIGHE, 45, "[Raggio+]");
        }
        mvprintw(RIGHE + 1, 0, "Frecce: muovi  p/n: cambia stanza  q: esci");
        refresh();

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
            case 'p':
                if (livelli.vaiPrecedente()) {
                    giocatore.muovi(1 - giocatore.getX(), 1 - giocatore.getY());
                }
                break;
            case 'n':
                if (livelli.vaiSuccessivo()) {
                    giocatore.muovi(1 - giocatore.getX(), 1 - giocatore.getY());
                }
                break;
            case 'q':
                inGioco = false;
                break;
        }

        if (inGioco && (dx != 0 || dy != 0)) {
            int nx = giocatore.getX() + dx;
            int ny = giocatore.getY() + dy;

            if (stanza->isLibera(nx, ny)) {
                giocatore.muovi(dx, dy);
                int sec = stanza->raccogliItem(giocatore.getX(), giocatore.getY());
                if (sec > 0) {
                    fineBonus = time(0) + sec;
                }
            }
        }
    }

    bool vittoria = livelli.isVuota();
    livelli.svuota();
    menu.finePartita(vittoria, giocatore.getPunteggio());
}

int main() {
    srand(time(0));

    initscr();
    curs_set(0);
    cbreak();
    noecho();
    keypad(stdscr, true);

    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_WHITE, COLOR_BLACK);
        init_pair(2, COLOR_YELLOW, COLOR_BLACK);
        init_pair(3, COLOR_GREEN, COLOR_BLACK);
        init_pair(4, COLOR_CYAN, COLOR_BLACK);
    }

    Menu menu;
    bool attivo = true;

    while (attivo) {
        int scelta = menu.mostraPrincipale();
        if (scelta == 1) {
            giocaPartita(menu);
        } else if (scelta == 2) {
            menu.mostraClassifica();
        } else {
            attivo = false;
        }
    }

    endwin();
    return 0;
}
