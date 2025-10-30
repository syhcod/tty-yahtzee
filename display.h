/* display.h*/
#ifndef DISPLAY
#define DISPLAY

#include <ncurses.h>

void init_display();
void resize();
void render_table();
void render_dice();

void cleanup();
int get_key();

void set_dice(char i, char x);
void set_score(char i, char x);
void set_message(char* txt);
void rem_message();

// Cursor control API (call these from main/input code)
void cursor_reset_for_current_player(void);
void cursor_move(int dir);                 // dir = +1 (down) or -1 (up)
int  cursor_get_row(void);
bool cursor_commit_prediction(void);       // apply predict(current_player)[cursor_row]

bool confirm_home(void);


#endif	/* display.h*/
