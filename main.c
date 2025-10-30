#include <stdio.h>
#include <ncurses.h>
#include <locale.h>
#include <unistd.h>
#include "score.h"
#include "rng.h"
#include "display.h"
#include "dice.h"
#include "E_VAR.h"
#include "TCP_Controller.h"

// #define DEBUG 

void test() {
    unsigned char i, x;
    printf("Welcome to TTY Yahtzee!\n");
    while (1) {
        scanf("%hhu %hhu", &i, &x);
        put_score(0, i, x);
        for (int j = 0; j <= TOTAL; j++) {
            printf("%s:\t", score_name[j]);
            if (j == SUBTOTAL) printf("%d / 63", get_score(0, j));
            else if (is_done(0, j)) printf("%d", get_score(0, j));
            printf("\n");
        }
    }
}

bool do_game() {
#ifdef USE_TCP_CONTROLLER
    bool not_quit = true;
    bool home = false;
    init_display();

    // ---- Lobby: wait for phones, show count, start on 'p' or Enter ----
    int started = 0;
    while (!started) {
        // draw lobby screen
        erase();
        mvprintw(1, 2, "TTY Yahtzee — Waiting Room");
        mvprintw(3, 2, "Connect your phone(s) with the controller app.");
        mvprintw(5, 2, "Players connected: %d", ctrl_get_connected_count());
        mvprintw(7, 2, "Press ROLL (p) or ENTER on any phone to start.");
        mvprintw(9, 2, "Or press Q to quit.");
        refresh();

        int from = -1;
        int netch = ctrl_poll_char(&from);
        int kch   = getch();
        int ch    = (netch != -1) ? netch : kch;
        if (ch == 'q' || ch == 'Q') { cleanup(); ctrl_shutdown(); return 0; }
        if ((ch == 'p' || ch == '\n') && ctrl_get_connected_count() > 0) {
            started = 1;
            break;
        }
        napms(100);
    }

    player_count = (unsigned char)ctrl_get_connected_count();
    if (player_count == 0) player_count = 1; // fallback safety
#else
    bool not_quit = true;
    bool home = false;
    init_display();
    player_count = 2; // for testing without TCP
#endif
    init_score(player_count);
    // initial player
    current_player = 0;
    // draw full UI onces
    render_table();
    render_dice();

    int ch;
    while (1) {
        int from_player = -1;
        int netch = ctrl_poll_char(&from_player);   // controller byte, if any
        int kch   = get_key();                      // keyboard (non-blocking if you've set nodelay)
        if (netch != -1) ch = netch;
        else             ch = kch;
        if (ch == 'q' || ch == 'Q') {
            not_quit = false;
            break;
        }
        switch (ch)
        {
        case KEY_RESIZE:
            resize();
            render_dice();
            break;
        case '\n':
        case KEY_ENTER:
            add_buffer(current_player, '\n');
            if (is_rolling() || get_rolls_left() == 3) break;
            cursor_commit_prediction();
            cursor_reset_for_current_player();
            reset_dice();
            render_table();
            render_dice();
#if defined(DEBUG)
        case ']':
#endif
            current_player++;
            if (current_player >= player_count) current_player = 0;
            render_table();
            render_dice();
            break;
        case 'p':
            if (is_turn_finished()) break;
            add_buffer(current_player, 'p');
            roll_sort(is_konami(current_player));
            render_table();
            render_dice();
            break;
        case KEY_UP:
            add_buffer(current_player, 'u');
            cursor_move(-1);
            render_table();
            render_dice();
            break;
        case KEY_DOWN:
            add_buffer(current_player, 'd');
            cursor_move(1);
            render_table();
            render_dice();
            break;
        case KEY_LEFT:
            add_buffer(current_player, 'l');
            break;
        case KEY_RIGHT:
            add_buffer(current_player, 'r');
            break;
        case 'a':
            ASCII_ONLY = !ASCII_ONLY;
            render_table();
            render_dice();
            break;
        case 'h':
            home = true;
            break;
#ifdef DEBUG
        case 'k':
            toggle_konami(current_player);
            break;
        case 'o':
            reset_dice();
            render_dice();
            break;
        case '[':
            if (current_player == 0) current_player = player_count - 1;
            else current_player--;
            render_table();
            render_dice();
            break;
#endif
        case '1':
            if (is_rolling() || get_rolls_left() == 3) break;
            choose_die(0);
            render_table();
            render_dice();
            break;
        case '2':
            if (is_rolling() || get_rolls_left() == 3) break;
            choose_die(1);
            render_table();
            render_dice();
            break;
        case '3':
            if (is_rolling() || get_rolls_left() == 3) break;
            choose_die(2);
            render_table();
            render_dice();
            break;
        case '4':
            if (is_rolling() || get_rolls_left() == 3) break;
            choose_die(3);
            render_table();
            render_dice();
            break;
        case '5':
            if (is_rolling() || get_rolls_left() == 3) break;
            choose_die(4);
            render_table();
            render_dice();
            break;
        default:
            break;
        }
        if (home) break;
        if (is_rolling()) {
            rolling();
            render_dice();
            napms(50);  // curses-friendly sleep in ms
        }
    }
    
    cleanup();
    return not_quit;
}

int main() {
    printf("TTY Yahtzee starting...\n");
    setlocale(LC_ALL, "");
    init_rng();
    ctrl_start_server();
    while (do_game()) {}
    ctrl_shutdown();
    return 0;
}