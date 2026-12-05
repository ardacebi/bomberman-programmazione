#include <ncurses.h>

int main() {

    initscr();

    mvprintw(2, 5, "BOMBERMAN ASCII");

    mvprintw(5, 10, "@");
    mvprintw(5, 15, "#");
    mvprintw(8, 10, "O");

    refresh();

    getch();

    endwin();

    return 0;
}
