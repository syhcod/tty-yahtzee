#include <ncurses.h>
#include <string.h>
// #include "display.h"
#include "score.h"
#include "dice.h"
#include "E_VAR.h"
#include "hands.h"

#define NUM_SCORES 14

const int DIE_H     = 5;
const int DIE_W     = 7;
const int DIE_GAP   = 2;

unsigned char cursor_row = 0;

static const char* DICE_ART[7][5] = {
    {
        "┌─────┐",
        "│     │",
        "│     │",
        "│     │",
        "└─────┘"
    },{
        "┌─────┐",
        "│     │",
        "│  ●  │",
        "│     │",
        "└─────┘"
    },{
        "┌─────┐",
        "│ ●   │",
        "│     │",
        "│   ● │",
        "└─────┘"
    },{
        "┌─────┐",
        "│ ●   │",
        "│  ●  │",
        "│   ● │",
        "└─────┘"
    },{
        "┌─────┐",
        "│ ● ● │",
        "│     │",
        "│ ● ● │",
        "└─────┘"
    },{
        "┌─────┐",
        "│ ● ● │",
        "│  ●  │",
        "│ ● ● │",
        "└─────┘"
    },{
        "┌─────┐",
        "│ ● ● │",
        "│ ● ● │",
        "│ ● ● │",
        "└─────┘"
    }
};

static const char* DICE_ASCII[7][5] = {
    {
        "+-----+",
        "|     |",
        "|     |",
        "|     |",
        "+-----+"
    },{
        "+-----+",
        "|     |",
        "|  o  |",
        "|     |",
        "+-----+"
    },{
        "+-----+",
        "| o   |",
        "|     |",
        "|   o |",
        "+-----+"
    },{
        "+-----+",
        "| o   |",
        "|  o  |",
        "|   o |",
        "+-----+"
    },{
        "+-----+",
        "| o o |",
        "|     |",
        "| o o |",
        "+-----+"
    },{
        "+-----+",
        "| o o |",
        "|  o  |",
        "| o o |",
        "+-----+"
    },{
        "+-----+",
        "| o o |",
        "| o o |",
        "| o o |",
        "+-----+"
    }
};

typedef struct {
    WINDOW* win;
    int win_h, win_w, win_y, win_x;
} Table;

Table table = {0};

static void draw_box(WINDOW* w, int h, int wdt, const char* title) {
    // pick glyph set based on ASCII_ONLY flag
    const char *TL, *TR, *BL, *BR, *H, *V;
    if (ASCII_ONLY) {
        TL = "+"; TR = "+"; BL = "+"; BR = "+"; H = "-"; V = "|";
    } else {
        TL = "┌"; TR = "┐"; BL = "└"; BR = "┘"; H = "─"; V = "│";
    }

    // top border
    mvwaddstr(w, 0, 0, TL);
    for (int x = 1; x < wdt-1; ++x) mvwaddstr(w, 0, x, H);
    mvwaddstr(w, 0, wdt-1, TR);

    // sides
    for (int y = 1; y < h-1; ++y) {
        mvwaddstr(w, y, 0, V);
        mvwaddstr(w, y, wdt-1, V);
    }

    // bottom border
    mvwaddstr(w, h-1, 0, BL);
    for (int x = 1; x < wdt-1; ++x) mvwaddstr(w, h-1, x, H);
    mvwaddstr(w, h-1, wdt-1, BR);

    // Optional centered title: overwrite the top border with the title text
    if (title && *title) {
        int len = (int)strlen(title);            // title is ASCII in our use
        int start = (wdt - len) / 2;
        if (start < 1) start = 1;                // keep corners intact
        if (start + len > wdt-1) len = (wdt-1) - start;
        // Write the title over the horizontal line
        mvwaddnstr(w, 0, start, title, len);
    }
}

static void draw_dice_area(int top, int left, unsigned char val, unsigned char i) {
    int dx = left + i * (DIE_W + DIE_GAP);
    int dy = top;
    if (val > 6) {
        printf("ERROR: Non-valid die value was passed as input(Display.c)\n");
        val = 0; // safety
    }
    for (int r = 0; r < DIE_H; ++r) {
        if (ASCII_ONLY) mvprintw(dy + r, dx, "%s", DICE_ASCII[val][r]);
        else mvprintw(dy + r, dx, "%s", DICE_ART[val][r]);
    }
}

static void layout_table(int term_h, int term_w) {
    table.win_h = NUM_SCORES + 4;
    table.win_w = 16 + 4 * player_count;
    table.win_y = 1;
    table.win_x = 2;
}

void render_table() {
    // parent first
    erase();
    mvprintw(0, 2, "영희's Yahtzee (press q to quit)");
    refresh();

    if (!table.win) {
        table.win = newwin(table.win_h, table.win_w, table.win_y, table.win_x);
    }

    werase(table.win);
    draw_box(table.win, table.win_h, table.win_w, " Score Table ");

    for (int j = 0; j < player_count; ++j) {
        mvwprintw(table.win, 1, 15 + 4 * j, "P%d", j + 1);
    }

    for (int i = 0; i < NUM_SCORES; ++i) {        
        bool highlight = (i == cursor_row);
        if (highlight) wattron(table.win, A_REVERSE);
        mvwprintw(table.win, i + 2, 2,  "%-12s", score_name[i]);
        if (highlight) wattroff(table.win, A_REVERSE);
        for (int j = 0; j < player_count; ++j) {
            if (get_score(j, i) > 0 && i == YAHTZEE) {
                wattron(table.win, COLOR_PAIR(3));
                mvwprintw(table.win, i + 2, 15 + 4 * j, "%3d", get_score(j, i));
                wattroff(table.win, COLOR_PAIR(3));
            } else if (j == current_player) {
                unsigned char* prediction = predict(j);
                if (is_done(j, i)) {
                    wattron(table.win, COLOR_PAIR(4));
                    mvwprintw(table.win, i + 2, 15 + 4 * j, "%3d", get_score(j, i));
                    wattroff(table.win, COLOR_PAIR(4));
                } else {
                    if (highlight) mvwprintw(table.win, i + 2, 14 + 4 * j, ">   <");
                    wattron(table.win, COLOR_PAIR(5));
                    mvwprintw(table.win, i + 2, 15 + 4 * j, "%3d", prediction[i]);
                    wattroff(table.win, COLOR_PAIR(5));
                }
            } else {
                if (is_done(j, i)) {
                    mvwprintw(table.win, i + 2, 15 + 4 * j, "%3d", get_score(j, i));
                } else {
                    mvwprintw(table.win, i + 2, 15 + 4 * j, "   ");
                }
            }
        }
    }
    wrefresh(table.win);
}

void render_dice() {
    refresh();
    int dice_top  = 2;
    int dice_left = table.win_x + table.win_w + 4; // offset to the right of table
    for (int i = 0; i < 5; ++i) {
        mvprintw(dice_top - 1, dice_left + 3 + 9 * i, "%d", i + 1);
        mvprintw(dice_top + 5 + 3, dice_left + 3 + 9 * i, "%d", i + 1);
        if (is_chosen(i)) {
            // highlight chosen dice
            attron(COLOR_PAIR(1));
            draw_dice_area(dice_top, dice_left, get_die(i), i);
            attroff(COLOR_PAIR(1));
        } else {
            draw_dice_area(dice_top + DIE_H + DIE_GAP * 2, dice_left, get_die(i), i);
        }
    }
    mvprintw(0, dice_left + 5, "Rolls: %d / 3", 3 - get_rolls_left());
    if (get_rolls_left() == 1) {
        attron(A_BOLD | COLOR_PAIR(2));
        mvprintw(0, dice_left + 22, " LAST ROLL ");
        attroff(A_BOLD | COLOR_PAIR(2));
    } else if( get_rolls_left() == 0) {
        attron(A_BOLD | COLOR_PAIR(3));
        mvprintw(0, dice_left + 22, " NO ROLLS LEFT ");
        attroff(A_BOLD | COLOR_PAIR(3));
    }
}

void init_display() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    nodelay(stdscr, TRUE);  // make getch() non-blocking for animation

    start_color();
    use_default_colors();
    init_pair(1, COLOR_BLUE, -1);           // Blue text for chosen dice
    init_pair(2, COLOR_GREEN, -1);          // Green text for possible scores
    init_pair(3, -1, COLOR_YELLOW);         // Yellow text for Yahtzee bonus
    init_pair(4, -1, COLOR_CYAN);           // Color for current player
    init_pair(5, COLOR_MAGENTA, COLOR_CYAN); // Color for prediction
    init_pair(6, COLOR_BLACK, COLOR_YELLOW); // Color for Yahtzee bonus

    layout_table(LINES, COLS);

    if (table.win) {
        delwin(table.win);
        table.win = NULL;
    }
    table.win = newwin(table.win_h, table.win_w, table.win_y, table.win_x);

    // render_table();
    // render_dice();
}

void cleanup() {
    if (table.win) {
        delwin(table.win);
        table.win = NULL;
    }
    endwin();
}

int get_key() {
    return getch();
}

void resize() {
    resizeterm(0, 0);
    layout_table(LINES, COLS);

    if (!table.win) {
        table.win = newwin(table.win_h, table.win_w, table.win_y, table.win_x);
    } else {
        wresize(table.win, table.win_h, table.win_w);
        mvwin(table.win, table.win_y, table.win_x);
    }

    render_table();
}


// ----- Cursor helpers -----
static int is_forbidden_row(int r) {
    return (r == SUBTOTAL || r == TOTAL);
}

static int is_selectable_for_player(int r, unsigned char player) {
    if (r < 0 || r >= NUM_SCORES) return 0;
    if (is_forbidden_row(r)) return 0;
    // Do not allow selecting already-used categories
    if (is_done(player, (unsigned char)r)) return 0;
    return 1;
}

void cursor_reset_for_current_player(void) {
    // Find first selectable row for the current player; fall back to CHOICE if everything used.
    for (int r = ACE; r < NUM_SCORES; ++r) {
        if (is_selectable_for_player(r, current_player)) {
            cursor_row = r;
            return;
        }
    }
    // Fallbacks: prefer CHOICE if still available, otherwise keep current.
    if (!is_forbidden_row(CHOICE)) cursor_row = CHOICE;
}

void cursor_move(int dir) {
    if (dir == 0) return;
    // travel up/down, skip forbidden and already-done rows; wrap-around
    int r = cursor_row;
    for (int k = 0; k < NUM_SCORES; ++k) {
        r = (r + dir + NUM_SCORES) % NUM_SCORES;
        if (is_selectable_for_player(r, current_player)) {
            cursor_row = r;
            break;
        }
    }
    // redraw just the table; dice remain as-is
    render_table();
}

int cursor_get_row(void) {
    return cursor_row;
}

bool cursor_commit_prediction(void) {
    // Guard: only valid, selectable rows
    if (is_forbidden_row(cursor_row)) return false;
    if (is_done(current_player, (unsigned char)cursor_row)) return false;

    // Acquire prediction for the current player and commit to score table
    // Note: predict() expected to return an array[NUM_SCORES] of predicted scores
    unsigned char* prediction = predict(current_player);
    unsigned short val = prediction[cursor_row];
    bool ok = put_score(current_player, (unsigned char)cursor_row, val);

    // After committing, typically you would also:
    // - stop rolling state
    // - reset rolls_left
    // Those behaviors likely live in your game logic, not the display layer.

    render_table();
    return ok;
}