#include <ncurses.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUTTONS 10

typedef struct {
    int start_y, start_x;
    int height, width;
    int active;  // Is this button currently selected?
    int id;      // Button identifier
    char *label;
    void (*callback)(int);  // Function to call when activated
} Button;

Button buttons[MAX_BUTTONS];
int button_count = 0;
int current_button = 0;  // Index of currently selected button

// Example callback functions
void button1_action(int id) {
    mvprintw(0, 0, "Button 1 activated!   ");
    refresh();
    napms(500);
}

void button2_action(int id) {
    mvprintw(0, 0, "Button 2 activated!   ");
    refresh();
    napms(500);
}

void button3_action(int id) {
    mvprintw(0, 0, "Button 3 activated!   ");
    refresh();
    napms(500);
}

void add_button(const char *label, void (*callback)(int)) {
    if (button_count >= MAX_BUTTONS) return;

    Button *btn = &buttons[button_count];
    btn->height = 3;
    btn->width = strlen(label) + 4;
    btn->active = 0;
    btn->id = button_count;
    btn->label = strdup(label);
    btn->callback = callback;

    button_count++;
}

void position_buttons() {
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    // Calculate total width needed
    int total_width = 0;
    for (int i = 0; i < button_count; i++) {
        total_width += buttons[i].width;
    }

    // Add spacing between buttons
    int spacing = 2;
    total_width += (button_count - 1) * spacing;

    // Start X position to center all buttons
    int start_x = (max_x - total_width) / 2;
    int y_pos = max_y / 2 - 1;  // Center vertically

    // Position each button
    int current_x = start_x;
    for (int i = 0; i < button_count; i++) {
        buttons[i].start_y = y_pos;
        buttons[i].start_x = current_x;
        current_x += buttons[i].width + spacing;
    }
}

void draw_button(Button *btn) {
    // Draw button border with selection highlighting
    if (btn->active) {
        attron(A_REVERSE | A_BOLD);
    } else {
        attron(A_NORMAL);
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
        attroff(A_REVERSE | A_BOLD);
    } else {
        attroff(A_NORMAL);
    }
}

void draw_all_buttons() {
    for (int i = 0; i < button_count; i++) {
        draw_button(&buttons[i]);
    }
}

void select_button(int index) {
    // Deactivate current button
    buttons[current_button].active = 0;

    // Activate new button
    current_button = index;
    buttons[current_button].active = 1;

    // Show which button is selected
    mvprintw(LINES - 4, 0, "Selected: Button %d (%s)    ",
             current_button + 1, buttons[current_button].label);
    refresh();
}

void activate_current_button() {
    buttons[current_button].callback(current_button);
}

int main() {
    // Initialize ncurses
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);  // Hide cursor

    // Initialize colors
    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_WHITE, COLOR_BLUE);
        init_pair(2, COLOR_YELLOW, COLOR_BLACK);
        init_pair(3, COLOR_GREEN, COLOR_BLACK);
    }

    // Add some buttons
    add_button("Button 1", button1_action);
    add_button("Button 2", button2_action);
    add_button("Button 3", button3_action);

    // Position buttons in the center
    position_buttons();

    // Select first button by default
    select_button(0);

    int ch;
    int running = 1;

    while (running) {
        clear();

        // Draw title
        attron(A_BOLD);
        mvprintw(1, (COLS - 20) / 2, "BUTTON NAVIGATION DEMO");
        attroff(A_BOLD);

        // Draw all buttons
        draw_all_buttons();

        // Show instructions
        mvprintw(LINES - 3, 0, "Use LEFT/RIGHT arrows to switch buttons");
        mvprintw(LINES - 2, 0, "Press ENTER to activate selected button");
        mvprintw(LINES - 1, 0, "Press 'q' to quit");

        refresh();

        ch = getch();

        switch(ch) {
            case KEY_LEFT:
                // Move to previous button
                if (current_button > 0) {
                    select_button(current_button - 1);
                }
                break;

            case KEY_RIGHT:
                // Move to next button
                if (current_button < button_count - 1) {
                    select_button(current_button + 1);
                }
                break;

            case '\n':  // Enter key
            case KEY_ENTER:
                activate_current_button();
                break;

            case 'q':
            case 'Q':
                running = 0;
                break;
        }
    }

    // Clean up
    for (int i = 0; i < button_count; i++) {
        free(buttons[i].label);
    }

    endwin();

    return 0;
}
