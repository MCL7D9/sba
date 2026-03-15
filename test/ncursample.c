#include <ncurses.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    int start_y, start_x;
    int height, width;
    int active;
    char *label;
} Button;

void init_button(Button *btn, const char *label) {
    btn->height = 3;
    btn->width = strlen(label) + 4;  // Add padding
    btn->active = 0;
    btn->label = strdup(label);

    // Position in the middle of the screen
    getmaxyx(stdscr, btn->start_y, btn->start_x);
    btn->start_y = (btn->start_y - btn->height) / 2;
    btn->start_x = (btn->start_x - btn->width) / 2;
}

void draw_button(Button *btn) {
    // Draw button border
    if (btn->active) {
        attron(A_REVERSE);  // Highlight when active
    }

    // Draw top border
    mvhline(btn->start_y, btn->start_x, ACS_HLINE, btn->width);
    mvaddch(btn->start_y, btn->start_x, ACS_ULCORNER);
    mvaddch(btn->start_y, btn->start_x + btn->width - 1, ACS_URCORNER);

    // Draw middle (with label)
    mvhline(btn->start_y + 1, btn->start_x, ' ', btn->width);
    mvaddch(btn->start_y + 1, btn->start_x, ACS_VLINE);
    mvaddch(btn->start_y + 1, btn->start_x + btn->width - 1, ACS_VLINE);

    // Print label centered
    int label_x = btn->start_x + (btn->width - strlen(btn->label)) / 2;
    mvprintw(btn->start_y + 1, label_x, "%s", btn->label);

    // Draw bottom border
    mvhline(btn->start_y + 2, btn->start_x, ACS_HLINE, btn->width);
    mvaddch(btn->start_y + 2, btn->start_x, ACS_LLCORNER);
    mvaddch(btn->start_y + 2, btn->start_x + btn->width - 1, ACS_LRCORNER);

    if (btn->active) {
        attroff(A_REVERSE);
    }

    refresh();
}

int main() {
    // Initialize ncurses
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);  // Hide cursor

    // Initialize colors (optional)
    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_WHITE, COLOR_BLUE);
    }

    Button button;
    init_button(&button, "Press Enter");

    int ch;
    int running = 1;

    while (running) {
        clear();
        draw_button(&button);

        // Show instructions
        mvprintw(LINES - 2, 0, "Press ENTER to activate button");
        mvprintw(LINES - 1, 0, "Press 'q' to quit");
        refresh();

        ch = getch();

        switch(ch) {
            case '\n':  // Enter key
            case KEY_ENTER:
                button.active = !button.active;  // Toggle active state

                if (button.active) {
                    // Show activation message
                    mvprintw(2, 0, "Button activated!");
                } else {
                    mvprintw(2, 0, "Button deactivated!   ");
                }
                refresh();
                napms(500);  // Show message for 500ms
                break;

            case 'q':
            case 'Q':
                running = 0;
                break;
        }
    }

    // Clean up
    free(button.label);
    endwin();

    return 0;
}
