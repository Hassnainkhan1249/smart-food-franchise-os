#include <ncurses.h>

int main() {
    initscr();
    noecho();
    cbreak();

    int choice;
    while (1) {
        clear();
        mvprintw(1, 5, "SMART FOOD FRANCHISE SYSTEM");
        mvprintw(3, 5, "1. View Menu");
        mvprintw(4, 5, "2. Add Order");
        mvprintw(5, 5, "3. Report");
        mvprintw(6, 5, "4. Exit");
        mvprintw(8, 5, "Choice: ");
        refresh();

        choice = getch();

        clear();
        if (choice == '1') {
            mvprintw(3, 5, "MENU:");
            mvprintw(5, 5, "1) Burger - 500");
            mvprintw(6, 5, "2) Pizza - 800");
            mvprintw(7, 5, "3) Fries - 200");
            mvprintw(8, 5, "4) Cola - 100");
        }
        else if (choice == '2') {
            mvprintw(5, 5, "Order placed successfully");
            mvprintw(7, 5, "Cooking...");
            mvprintw(9, 5, "Order delivered");
        }
        else if (choice == '3') {
            mvprintw(5, 5, "Regular Sales: OK");
            mvprintw(6, 5, "Waiter Sales: OK");
        }
        else if (choice == '4') {
            endwin();
            return 0;
        }
        else {
            mvprintw(5, 5, "Invalid choice");
        }

        mvprintw(12, 5, "Press any key to continue...");
        getch();
    }
}

