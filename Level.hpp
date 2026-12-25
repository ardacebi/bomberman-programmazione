#ifndef LEVEL_HPP
#define LEVEL_HPP

const int RIGHE = 21;
const int COLONNE = 41;

class Level {
protected:
    char mappa[RIGHE][COLONNE];
    int numero;

public:
    Level(int num = 1);

    int getNumero() const;
    bool isDentro(int x, int y) const;
    void setCella(int x, int y, char c);
    bool isLibera(int x, int y) const;
    bool isDistruttibile(int x, int y) const;

    bool generaItemCasuale(int x, int y);
    int raccogliItem(int x, int y);
    void disegna() const;
};

#endif
