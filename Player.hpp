#ifndef PLAYER_HPP
#define PLAYER_HPP

class Player {

private:

    int x;
    int y;
    int vite;
    int punteggio;

public:

    Player();

    int getX() const;
    int getY() const;
    int getVite() const;
    int getPunteggio() const;
    void muovi(int dx, int dy);
    void resetPosizione();
    
    void perdiVita();
    void aggiungiPunti(int punti);

};

#endif
