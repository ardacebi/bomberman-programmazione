#include <ncurses.h>
#include <cstdlib>
#include <ctime>
#include "Player.hpp"
#include "Bomb.hpp"
#include "Enemy.hpp"
#include "LevelList.hpp"
#include "Menu.hpp"


// Disegna una fiamma
void disegnaFiamma(int x, int y) {

    attron(COLOR_PAIR(2));
    mvaddch(y, x, '*');
    attroff(COLOR_PAIR(2));

}

void controllaNemici(int x, int y, Enemy nemici[2],
                     Level* stanza, Player& giocatore) {

    for (int i = 0; i < 2; i++) {

        if (nemici[i].isAttivo() &&
            nemici[i].getX() == x &&
            nemici[i].getY() == y) {

            nemici[i].elimina();

            giocatore.aggiungiPunti(100);

            stanza->generaItemCasuale(x, y);
        }
    }
}

// Gestisce l'esplosione della bomba
void esplodi(Bomb& bomba, Level* stanza, Player& giocatore,
             Enemy nemici[2]) {

    int bx = bomba.getX();
    int by = bomba.getY();
    int raggio = bomba.getRaggio();

    bool colpito = false;

    disegnaFiamma(bx, by);
    
    controllaNemici(bx, by, nemici, stanza, giocatore);            

    if (giocatore.getX() == bx && giocatore.getY() == by) {
        colpito = true;
    }

    int dx[4] = {1, -1, 0, 0};
    int dy[4] = {0, 0, 1, -1};

    for (int d = 0; d < 4; d++) {

        for (int i = 1; i <= raggio; i++) {

            int x = bx + dx[d] * i;
            int y = by + dy[d] * i;

            if (!stanza->isDentro(x, y)) {
                break;
            }

            bool muro = stanza->isDistruttibile(x, y);

            if (!stanza->isLibera(x, y) && !muro) {
                break;
            }

            if (muro) {
                stanza->setCella(x, y, ' ');
                giocatore.aggiungiPunti(10);
                stanza->generaItemCasuale(x, y);
            }

            disegnaFiamma(x, y);
            controllaNemici(x, y, nemici, stanza, giocatore);

            if (giocatore.getX() == x && giocatore.getY() == y) {
                colpito = true;
            }

            if (muro) {
                break;
            }
        }
    }

    refresh();
    napms(300);

    if (colpito) {

        giocatore.perdiVita();

        giocatore.muovi(
            1 - giocatore.getX(),
            1 - giocatore.getY()
        );
    }
}


// Inizializza i due nemici
void inizializzaNemici(Enemy nemici[2], Level* stanza) {

    int trovati = 0;

    for (int y = RIGHE - 2; y >= 1 && trovati < 2; y--) {

        for (int x = COLONNE - 2; x >= 1 && trovati < 2; x--) {

            int distanza = abs(x - 1) + abs(y - 1);

            if (!stanza->isLibera(x, y) || distanza < 8) {
                continue;
            }

            if (trovati == 1) {

                int distanzaNemici =
                    abs(x - nemici[0].getX()) +
                    abs(y - nemici[0].getY());

                if (distanzaNemici < 5) {
                    continue;
                }
            }

            nemici[trovati].inizializza(x, y, trovati + 1);

            trovati++;
        }
    }
}


// Gestisce la partita
void giocaPartita(Menu& menu) {

    Player giocatore;
    Bomb bombe[5];

    const int TEMPO_INIZIALE = 120;
    int bonusTempo = 0;

    int tempoRimanente[5];

    for (int i = 0; i < 5; i++) {
        tempoRimanente[i] = TEMPO_INIZIALE;
    }

    LevelList livelli(5);

    Enemy nemici[5][2];

    bool nemiciInizializzati[5] = {
        false, false, false, false, false
    };

    time_t fineBonus = 0;

    bool inGioco = true;
    bool ridisegna = true;
    bool bonusMostrato = false;

    timeout(100);
    time_t ultimoTempo = time(NULL);

    while (inGioco && !livelli.isVuota() &&
           giocatore.getVite() > 0) {

        Level* stanza = livelli.getCorrente();

        int indiceStanza = stanza->getNumero() - 1;
        Bomb& bomba = bombe[indiceStanza];
        bool cambiato = false;


        // Inizializza i nemici della stanza
        if (!nemiciInizializzati[indiceStanza]) {

            inizializzaNemici(nemici[indiceStanza], stanza);

            nemiciInizializzati[indiceStanza] = true;

            cambiato = true;
        }


        // Controlla la bomba
        if (bomba.eScaduta()) {

            esplodi(bomba, stanza, giocatore,
                    nemici[indiceStanza]);

            bomba.disattiva();

            cambiato = true;
        }

        if (giocatore.getVite() <= 0) {
            break;
        }

        // Muove i nemici
        for (int i = 0; i < 2; i++) {

            if (nemici[indiceStanza][i].isAttivo()) {

                int vecchiaX = nemici[indiceStanza][i].getX();
                int vecchiaY = nemici[indiceStanza][i].getY();

                nemici[indiceStanza][i].muovi(
                    stanza,
                    giocatore.getX(),
                    giocatore.getY()
                );

                int nuovaX = nemici[indiceStanza][i].getX();
                int nuovaY = nemici[indiceStanza][i].getY();

                if (vecchiaX != nuovaX || vecchiaY != nuovaY) {

                    cambiato = true;

                    if (nuovaX == giocatore.getX() &&
                        nuovaY == giocatore.getY()) {

                        giocatore.perdiVita();

                        giocatore.muovi(
                            1 - giocatore.getX(),
                            1 - giocatore.getY()
                        );

                        break;
                    }
                }
            }
        }

        if (giocatore.getVite() <= 0) {
            break;
        }
        // Controlla se la stanza è completata
        if (!nemici[indiceStanza][0].isAttivo() &&
            !nemici[indiceStanza][1].isAttivo() &&
            giocatore.getVite() > 0) {

             // Bonus per il tempo residuo
            int bonusTempo = static_cast<int>(
                tempoRimanente[indiceStanza]
            );

            giocatore.aggiungiPunti(bonusTempo);   

            // Elimina la stanza corrente
            livelli.rimuoviCorrente();
            bonusTempo += tempoRimanente[indiceStanza];

            // Se ci sono altre stanze, posiziona il giocatore all'ingresso
            if (!livelli.isVuota()) {

                giocatore.muovi(
                    1 - giocatore.getX(),
                    1 - giocatore.getY()
                );
            }

            ridisegna = true;

            continue;
        }

        // Controlla il bonus
        bool bonusAttivo = time(0) < fineBonus;

        if (bonusAttivo != bonusMostrato) {

            bonusMostrato = bonusAttivo;
            cambiato = true;
        }


        // Decide se ridisegnare la schermata
        if (cambiato) {
            ridisegna = true;
        }


        // Disegna la schermata
        if (ridisegna) {

            stanza->disegna();

            // Disegna i nemici
            for (int i = 0; i < 2; i++) {

                if (nemici[indiceStanza][i].isAttivo()) {

                    int x = nemici[indiceStanza][i].getX();
                    int y = nemici[indiceStanza][i].getY();

                    attron(COLOR_PAIR(3));

                    if (nemici[indiceStanza][i].getTipo() == 1) {
                        mvaddch(y, x, 'e');
                    } else {
                        mvaddch(y, x, 'E');
                    }

                    attroff(COLOR_PAIR(3));
                }
            }


            // Disegna la bomba
            if (bomba.isAttiva()) {

                attron(COLOR_PAIR(2));
                mvaddch(bomba.getY(), bomba.getX(), 'O');
                attroff(COLOR_PAIR(2));
            }


            // Disegna il giocatore
            attron(COLOR_PAIR(4));
            mvaddch(giocatore.getY(), giocatore.getX(), '@');
            attroff(COLOR_PAIR(4));


           // Informazioni della partita
            move(RIGHE, 0);
            clrtoeol();

            printw("Livello %d | Rimanenti %d | Vite %d | Punti %d | Tempo %d",
                    stanza->getNumero(),
                    livelli.getConteggio(),
                    giocatore.getVite(),
                    giocatore.getPunteggio(),
                    tempoRimanente[indiceStanza]);

            if (bonusAttivo) {
                printw(" [Raggio+]");
            }

            // Comandi
            move(RIGHE + 1, 0);
            clrtoeol();

            printw("Frecce: muovi  SPAZIO: bomba  p/n: cambia stanza  q: esci");

            refresh();

            ridisegna = false;
        }


        // Legge il tasto
        int tasto = getch();

        // Aggiornamento del timer
        time_t adesso = time(NULL);

        if (adesso > ultimoTempo) {

            tempoRimanente[indiceStanza] -= adesso - ultimoTempo;

            ultimoTempo = adesso;

            ridisegna = true;
        }

        // Tempo scaduto
        if (tempoRimanente[indiceStanza] <= 0) {

            giocatore.perdiVita();

            tempoRimanente[indiceStanza] = TEMPO_INIZIALE;

            bomba.disattiva();

            giocatore.muovi(
                1 - giocatore.getX(),
                1 - giocatore.getY()
            );

            ridisegna = true;

            continue;
        }

        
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


            case ' ':

                if (!bomba.isAttiva()) {

                    int raggio = 2;

                    if (time(0) < fineBonus) {
                        raggio = 4;
                    }

                    bomba.piazza(
                        giocatore.getX(),
                        giocatore.getY(),
                        raggio
                    );

                    ridisegna = true;
                }

                break;


            case 'p':

                if (livelli.vaiPrecedente()) {

                    giocatore.muovi(
                        1 - giocatore.getX(),
                        1 - giocatore.getY()
                    );

                    ridisegna = true;
                }

                break;

            case 'n':

                if (livelli.vaiSuccessivo()) {

                    giocatore.muovi(
                        1 - giocatore.getX(),
                        1 - giocatore.getY()
                    );

                    ridisegna = true;
                }

                break;


                        case 'q':
                            inGioco = false;
                            break;
                    }


        // Movimento del giocatore
        if (inGioco && (dx != 0 || dy != 0)) {

            int nx = giocatore.getX() + dx;
            int ny = giocatore.getY() + dy;

            bool casellaBomba = bomba.isAttiva() &&
                                nx == bomba.getX() &&
                                ny == bomba.getY();

            bool nemicoPresente = false;

            for (int i = 0; i < 2; i++) {

                if (nemici[indiceStanza][i].isAttivo() &&
                    nemici[indiceStanza][i].getX() == nx &&
                    nemici[indiceStanza][i].getY() == ny) {

                    nemicoPresente = true;
                }
            }


            if (nemicoPresente) {

                giocatore.perdiVita();

                giocatore.muovi(
                    1 - giocatore.getX(),
                    1 - giocatore.getY()
                );

                ridisegna = true;
            }

            else if (!casellaBomba && stanza->isLibera(nx, ny)) {

                giocatore.muovi(dx, dy);

                int sec = stanza->raccogliItem(
                    giocatore.getX(),
                    giocatore.getY()
                );

                if (sec > 0) {
                    fineBonus = time(0) + sec;
                }

                ridisegna = true;
            }
        }
    }


    timeout(-1);

    bool vittoria = livelli.isVuota();
    giocatore.aggiungiPunti(bonusTempo);

    livelli.svuota();

    menu.finePartita(vittoria, giocatore.getPunteggio());
}


// Programma principale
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
        }
        else if (scelta == 2) {
            menu.mostraClassifica();
        }
        else {
            attivo = false;
        }
    }

    endwin();

    return 0;
}