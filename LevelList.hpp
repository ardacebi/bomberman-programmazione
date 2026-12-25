#ifndef LEVELLIST_HPP
#define LEVELLIST_HPP

#include "Level.hpp"

struct NodoLivello {
    Level livello;
    NodoLivello* prec;
    NodoLivello* next;
};

class LevelList {
protected:
    NodoLivello* first;
    NodoLivello* cur;
    NodoLivello* last;
    int conteggio;

public:
    LevelList(int numeroLivelli = 5);

    bool isVuota() const;
    int getConteggio() const;
    Level* getCorrente();
    bool vaiPrecedente();
    bool vaiSuccessivo();
    void rimuoviCorrente();
    void svuota();
};

#endif
