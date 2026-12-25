#include "Menu.hpp"
#include <ncurses.h>
#include <fstream>
#include <cstdlib>
#include <cstring>

using namespace std;

Menu::Menu() {
    numRecord = 0;
    carica();
}

// ordina la classifica in modo decrescente con bubble sort
void Menu::ordina() {
    for (int i = 0; i < numRecord - 1; i++) {
        for (int j = 0; j < numRecord - 1 - i; j++) {
            if (classifica[j].punti < classifica[j + 1].punti) {
                Record tmp = classifica[j];
                classifica[j] = classifica[j + 1];
                classifica[j + 1] = tmp;
            }
        }
    }
}

void Menu::carica() {
    numRecord = 0;
    ifstream inputFile;
    inputFile.open("classifica.txt");
    if (!inputFile) {
        return;
    }

    while (numRecord < MAX_RECORD && inputFile >> classifica[numRecord].nome >> classifica[numRecord].punti) {
        numRecord++;
    }

    inputFile.close();
    ordina();
}

void Menu::salva() const {
    ofstream outputFile;
    outputFile.open("classifica.txt");
    if (!outputFile) {
        return;
    }

    for (int i = 0; i < numRecord; i++) {
        outputFile << classifica[i].nome << " " << classifica[i].punti << "\n";
    }

    outputFile.close();
}

// mostra il menu iniziale e restituisce 1, 2 o 3
int Menu::mostraPrincipale() const {
    while (true) {
        clear();
        mvprintw(2, 4, "BOMBERMAN ASCII");
        mvprintw(4, 4, "1. Nuova partita");
        mvprintw(5, 4, "2. Visualizza classifica");
        mvprintw(6, 4, "3. Uscita");
        mvprintw(8, 4, "Premi 1, 2 o 3");
        refresh();

        int tasto = getch();
        if (tasto == '1') {
            return 1;
        }
        if (tasto == '2') {
            return 2;
        }
        if (tasto == '3' || tasto == 'q') {
            return 3;
        }
    }
}

// chiede quanti migliori giocatori visualizzare e stampa la classifica
void Menu::mostraClassifica() const {
    clear();
    mvprintw(2, 4, "CLASSIFICA");

    if (numRecord == 0) {
        mvprintw(4, 4, "Nessun punteggio salvato. Premi un tasto...");
        refresh();
        getch();
        return;
    }

    mvprintw(4, 4, "Quanti migliori giocatori vuoi vedere (max %d)? ", numRecord);
    refresh();

    char buf[16];
    echo();
    curs_set(1);
    getnstr(buf, 15);
    noecho();
    curs_set(0);

    int quanti = atoi(buf);
    if (quanti < 1) {
        quanti = 1;
    }
    if (quanti > numRecord) {
        quanti = numRecord;
    }

    for (int i = 0; i < quanti; i++) {
        mvprintw(6 + i, 4, "%d. %s - %d", i + 1, classifica[i].nome, classifica[i].punti);
    }
    mvprintw(8 + quanti, 4, "Premi un tasto per tornare al menu...");
    refresh();
    getch();
}

// chiede il nome a fine partita e aggiorna la classifica su file
void Menu::finePartita(bool vittoria, int punti) {
    clear();
    if (vittoria) {
        mvprintw(2, 4, "HAI VINTO!");
    } else {
        mvprintw(2, 4, "GAME OVER");
    }

    mvprintw(4, 4, "Punteggio finale: %d", punti);
    mvprintw(6, 4, "Inserisci il tuo nome: ");
    refresh();

    Record nuovo;
    nuovo.punti = punti;

    echo();
    curs_set(1);
    getnstr(nuovo.nome, MAX_NOME - 1);
    noecho();
    curs_set(0);

    if (strlen(nuovo.nome) == 0) {
        strcpy(nuovo.nome, "Anonimo");
    }
    for (int i = 0; nuovo.nome[i] != '\0'; i++) {
        if (nuovo.nome[i] == ' ') {
            nuovo.nome[i] = '_';
        }
    }

    if (numRecord < MAX_RECORD) {
        classifica[numRecord] = nuovo;
        numRecord++;
    }

    ordina();
    salva();
}
