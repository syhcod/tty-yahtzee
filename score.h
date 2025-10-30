#ifndef SCORE
#define SCORE
#include <stdbool.h> 

#define ACE			0
#define DEUCE		1
#define THREE		2
#define FOUR		3
#define FIVE		4
#define SIX			5
#define SUBTOTAL	6
#define CHOICE 		7
#define FOURCARD	8
#define FULLHOUSE	9
#define SSTRAIGHT	10
#define LSTRAIGHT	11
#define YAHTZEE		12
#define TOTAL		13

extern const char* score_name[];

extern const char* score_name_kor[];

void init_score(unsigned char num);
unsigned short get_score(unsigned char player, unsigned char i);
bool is_done(unsigned char player, unsigned char i);
bool put_score(unsigned char player, unsigned char i, unsigned short val);
void toggle_konami(unsigned char player);
bool is_konami(unsigned char player);
void add_buffer(unsigned char player, char new_char);

#endif
