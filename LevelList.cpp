#include "LevelList.hpp"
#include <cstdlib>

// costruisce la lista bidirezionale con i livelli iniziali
LevelList::LevelList(int numeroLivelli) {
    first = NULL;
    cur = NULL;
    last = NULL;
    conteggio = 0;

    for (int i = 1; i <= numeroLivelli; i++) {
        NodoLivello* nuovo = new NodoLivello;
        nuovo->livello = Level(i);
        nuovo->prec = last;
        nuovo->next = NULL;

        if (first == NULL) {
            first = nuovo;
            last = nuovo;
        } else {
            last->next = nuovo;
            last = nuovo;
        }
        conteggio++;
    }

    cur = first;
}

bool LevelList::isVuota() const {
    return first == NULL;
}

int LevelList::getConteggio() const {
    return conteggio;
}

Level* LevelList::getCorrente() {
    if (cur == NULL) {
        return NULL;
    }
    return &cur->livello;
}

bool LevelList::vaiPrecedente() {
    if (cur != NULL && cur->prec != NULL) {
        cur = cur->prec;
        return true;
    }
    return false;
}

bool LevelList::vaiSuccessivo() {
    if (cur != NULL && cur->next != NULL) {
        cur = cur->next;
        return true;
    }
    return false;
}

// elimina il livello corrente completato e aggiorna i puntatori
void LevelList::rimuoviCorrente() {
    if (cur == NULL) {
        return;
    }

    NodoLivello* daEliminare = cur;

    if (first == cur && cur == last) {
        first = NULL;
        cur = NULL;
        last = NULL;
    } else if (cur == first) {
        first = cur->next;
        first->prec = NULL;
        cur = first;
    } else if (cur == last) {
        last = cur->prec;
        last->next = NULL;
        cur = last;
    } else {
        cur->prec->next = cur->next;
        cur->next->prec = cur->prec;
        cur = cur->next;
    }

    delete daEliminare;
    conteggio--;
}

// libera tutti i nodi rimasti nella lista a fine partita
void LevelList::svuota() {
    while (!isVuota()) {
        rimuoviCorrente();
    }
}
