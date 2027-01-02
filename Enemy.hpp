#ifndef ENEMY_HPP
#define ENEMY_HPP

#include "Level.hpp"
#include <ctime>

class Enemy {

private:

    int x;
    int y;
    int tipo;
    bool attivo;

    time_t ultimoMovimento;

public:

    Enemy();

    void inizializza(int px, int py, int t);

    int getX() const;
    int getY() const;
    int getTipo() const;

    bool isAttivo() const;

    void muovi(Level* stanza, int playerX, int playerY);

    void elimina();

};

#endif