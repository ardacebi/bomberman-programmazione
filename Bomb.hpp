#ifndef BOMB_HPP
#define BOMB_HPP

#include <ctime>

class Bomb {

private:

    int x;
    int y;
    int raggio;

    time_t istantePiazzamento;
    bool attiva;

public:

    Bomb();

    void piazza(int x, int y, int raggio);

    bool isAttiva() const;
    bool eScaduta() const;

    int getX() const;
    int getY() const;
    int getRaggio() const;

    void disattiva();

};

#endif