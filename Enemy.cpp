
#include "Enemy.hpp"
#include <cstdlib>

// Costruttore
Enemy::Enemy() {

    x = 0;
    y = 0;
    tipo = 1;
    attivo = false;

    ultimoMovimento = 0;

}

// Inizializza il nemico
void Enemy::inizializza(int px, int py, int t) {

    x = px;
    y = py;
    tipo = t;

    attivo = true;

    ultimoMovimento = time(NULL);

}

int Enemy::getX() const {
    return x;
}

int Enemy::getY() const {
    return y;
}

int Enemy::getTipo() const {
    return tipo;
}

bool Enemy::isAttivo() const {
    return attivo;
}

// Elimina il nemico
void Enemy::elimina() {
    attivo = false;
}


// Movimento del nemico
void Enemy::muovi(Level* stanza, int playerX, int playerY) {

    if (!attivo) {
        return;
    }

    // Si muove al massimo una volta al secondo
    if (difftime(time(NULL), ultimoMovimento) < 1) {
        return;
    }

    ultimoMovimento = time(NULL);

    int nx = x;
    int ny = y;

    // Primo tipo: movimento casuale
    if (tipo == 1) {

        int direzione = rand() % 4;

        if (direzione == 0) nx++;
        if (direzione == 1) nx--;
        if (direzione == 2) ny++;
        if (direzione == 3) ny--;

        if (stanza->isLibera(nx, ny)) {
            x = nx;
            y = ny;
        }

        return;
    }


    // Secondo tipo: ricerca del percorso verso il giocatore

    bool visitato[RIGHE][COLONNE] = {};

    int primoX[RIGHE][COLONNE];
    int primoY[RIGHE][COLONNE];

    int codaX[RIGHE * COLONNE];
    int codaY[RIGHE * COLONNE];

    // Inizializza i percorsi
    for (int riga = 0; riga < RIGHE; riga++) {

        for (int colonna = 0; colonna < COLONNE; colonna++) {

            primoX[riga][colonna] = -1;
            primoY[riga][colonna] = -1;
        }
    }

    // Le quattro direzioni
    int dx[4] = {1, -1, 0, 0};
    int dy[4] = {0, 0, 1, -1};

    int inizio = 0;
    int fine = 0;

    // Partiamo dalla posizione del nemico
    codaX[fine] = x;
    codaY[fine] = y;
    fine++;

    visitato[y][x] = true;

    // Esplora le caselle raggiungibili
    while (inizio < fine) {

        int cx = codaX[inizio];
        int cy = codaY[inizio];

        inizio++;

        // Abbiamo raggiunto il giocatore
        if (cx == playerX && cy == playerY) {
            break;
        }

        for (int d = 0; d < 4; d++) {

            int xx = cx + dx[d];
            int yy = cy + dy[d];

            if (!stanza->isDentro(xx, yy)) {
                continue;
            }

            if (visitato[yy][xx]) {
                continue;
            }

            // Non attraversa i muri
            if (!stanza->isLibera(xx, yy) &&
                !(xx == playerX && yy == playerY)) {
                continue;
            }

            visitato[yy][xx] = true;

            // Memorizza la prima casella del percorso
            if (cx == x && cy == y) {

                primoX[yy][xx] = xx;
                primoY[yy][xx] = yy;

            } else {

                primoX[yy][xx] = primoX[cy][cx];
                primoY[yy][xx] = primoY[cy][cx];
            }

            codaX[fine] = xx;
            codaY[fine] = yy;
            fine++;
        }
    }

    // Se esiste un percorso, facciamo un passo
    if (primoX[playerY][playerX] != -1) {

        x = primoX[playerY][playerX];
        y = primoY[playerY][playerX];
    }

}
