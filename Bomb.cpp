#include "Bomb.hpp"

// Costruttore
Bomb::Bomb() {

    x = 0;
    y = 0;
    raggio = 2;

    istantePiazzamento = 0;
    attiva = false;

}

// Piazzamento della bomba
void Bomb::piazza(int px, int py, int r) {

    x = px;
    y = py;
    raggio = r;

    istantePiazzamento = time(NULL);

    attiva = true;

}

// Verifica se la bomba è attiva
bool Bomb::isAttiva() const {

    return attiva;

}

// Verifica se sono trascorsi 2 secondi
bool Bomb::eScaduta() const {

    return attiva && difftime(time(NULL), istantePiazzamento) >= 2;

}

int Bomb::getX() const {
    return x;
}

int Bomb::getY() const {
    return y;
}

int Bomb::getRaggio() const {
    return raggio;
}

// Disattiva la bomba
void Bomb::disattiva() {

    attiva = false;

}