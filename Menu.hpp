#ifndef MENU_HPP
#define MENU_HPP

const int MAX_RECORD = 100;
const int MAX_NOME = 32;

struct Record {
    char nome[MAX_NOME];
    int punti;
};

class Menu {
protected:
    Record classifica[MAX_RECORD];
    int numRecord;

    void ordina();
    void carica();
    void salva() const;

public:
    Menu();

    int mostraPrincipale() const;
    void mostraClassifica() const;
    void finePartita(bool vittoria, int punti);
};

#endif
