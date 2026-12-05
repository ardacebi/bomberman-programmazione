#include "Player.hpp"

// Costruttore
Player::Player() {

    x = 1;
    y = 1;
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