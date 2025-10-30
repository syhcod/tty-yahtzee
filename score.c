#include <stdio.h>
#include <stdlib.h>
#include "score.h"

typedef struct PScore {
	unsigned short scores[14];
	bool is_bonus;
	bool konami; // easter egg
	bool done[14];
	unsigned char match; // for checking konami code
} p_score;

p_score* Player = NULL;

void init_score(unsigned char num) {
	Player = (p_score*)malloc(sizeof(p_score) * num);
	for (int i = 0; i < num; i++) {
		for (int j = 0; j < 14; j++) {
			Player[i].scores[j] = 0;
			Player[i].done[j] = false;
		}
		Player[i].done[TOTAL] = true; // Total is always done
		Player[i].done[SUBTOTAL] = true; // Subtotal is always done
		Player[i].is_bonus = false;
		Player[i].konami = false;
	}
}

unsigned short get_score(unsigned char player, unsigned char i) {
	unsigned short* score = Player[player].scores;

	if (i <= 14) return score[i];
	else {
		printf("ERROR: Non-valid index value was passed as input(Score.c)\n");
		return 0;
	}
}

bool is_done(unsigned char player, unsigned char i) {
	bool* done = Player[player].done;

	if (i <= 14) return done[i];
	else {
		printf("ERROR: Non-valid index value was passed as input(Score.c)\n");
		return false;
	}
}

void update_sub(unsigned char player) {
	unsigned short* score = Player[player].scores;
	unsigned short subtotal = 0;
	for (int i = ACE; i <= SIX; i++) {
		subtotal += score[i];
	}
	score[SUBTOTAL] = subtotal;
	if (subtotal >= 63) {
		Player[player].is_bonus = true;
	}
}

void update_tot(unsigned char player) {
	unsigned short* score = Player[player].scores;
	unsigned short total = 0;
	for (int i = SUBTOTAL; i <= YAHTZEE; i++) {
		total += score[i];
	}
	if (Player[player].is_bonus) {
		total += 35;
	}
	score[TOTAL] = total;
}

// Returns true if succeeds, returns false if fails
bool put_score(unsigned char player, unsigned char i, unsigned short val) {
	unsigned short* score = Player[player].scores;
	bool* done = Player[player].done;
	if (i < TOTAL && i != SUBTOTAL) {
		score[i] = val;
		done[i] = true;
		if (i < SUBTOTAL) {
			update_sub(player);
		}
		update_tot(player);
		return true;
	} else {
		printf("ERROR: Non-valid index for score was passed as input(Score.c)\n");
		return false;
	}
}


const char* score_name[] = {
    "Aces",
    "Deuces",
    "Threes",
    "Fours",
    "Fives",
    "Sixes",
    "Subtotal",
    "Choice",
    "4 of a Kind",
    "Full House",
    "S. Straight",
    "L. Straight",
    "Yahtzee",
    "Total"
};

const char* score_name_kor[] = {
    "에이스",
    "듀스",
    "트레이",
    "포",
    "파이브",
    "식스",
    "소계",
    "초이스",
    "포 다이스",
    "풀 하우스",
    "S. 스트레이트",
    "L. 스트레이트",
    "요트",
    "총합 득점"
};

bool is_konami(unsigned char player) {
	return Player[player].konami;
}

void toggle_konami(unsigned char player) {
    // toggle konami mode for the player
    Player[player].konami = !is_konami(player);
}

void add_buffer(unsigned char player, char new_char) {
	unsigned char* match = &(Player[player].match);
	char konami_seq[16] = {'u', 'u', 'd', 'd', 'l', 'r', 'l', 'r', 'u', 'd', 'u', 'd', 'l', 'l', 'r', 'r'};
	if (new_char == konami_seq[*match]) {
		(*match)++;
		if (*match == 16) {
			toggle_konami(player);
			*match = 0;
		}
	} else {
		*match = 0;
	}
}