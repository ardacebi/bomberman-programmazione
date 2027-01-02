#include "Player.hpp"

// Costruttore
Player::Player() {

    resetPosizione();
    vite = 3;
    punteggio = 0;

}

int Player::getX() const {
    return x;
}

int Player::getY() const {
    return y;
}

int Player::getVite() const {
    return vite;
}

int Player::getPunteggio() const {
    return punteggio;
}

void Player::muovi(int dx, int dy) {

    x = x + dx;
    y = y + dy;

}

void Player::perdiVita() {
    vite--;
}

void Player::aggiungiPunti(int punti) {
    punteggio = punteggio + punti;
}

void Player::resetPosizione() {
    x = 1;
    y = 1;

}