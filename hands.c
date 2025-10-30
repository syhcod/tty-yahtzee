#include "hands.h"
#include "score.h"
#include "dice.h"

unsigned char scores[13] = {0};

unsigned char sub(unsigned char area, unsigned char counts[]) {
    return counts[area + 1] * (area + 1);
}

unsigned char choice(unsigned char counts[]) {
    unsigned char score = 0;
    for (int i = 1; i <= 6; i++) {
        score += counts[i] * i;
    }
    return score;
}

unsigned char four_card(unsigned char counts[]) {
    for (int i = 1; i <= 6; i++) {
        if (counts[i] >= 4) {
            unsigned char score = 0;
            for (int j = 1; j <= 6; j++) {
                score += counts[j] * j;
            }
            return score;
        }
    }
    return 0;
}

unsigned char full_house(unsigned char counts[]) {
    unsigned char score = 0;
    bool hasThree = false, hasTwo = false, full = false;
    for (int i = 1; i <= 6; i++) {
        if (counts[i] == 3) hasThree = true;
        if (counts[i] == 2) hasTwo = true;
        if (counts[i] == 5) full = true;
    }
    if (hasThree && hasTwo || full) {
        for (int j = 1; j <= 6; j++) {
            score += counts[j] * j;
        }
    }
    return score;
}

unsigned char s_straight(unsigned char counts[]) {
    if ((counts[1] && counts[2] && counts[3] && counts[4]) ||
        (counts[2] && counts[3] && counts[4] && counts[5]) ||
        (counts[3] && counts[4] && counts[5] && counts[6])) {
        return 15;
    }
    return 0;
}

unsigned char l_straight(unsigned char counts[]) {
    if ((counts[1] && counts[2] && counts[3] && counts[4] && counts[5]) ||
        (counts[2] && counts[3] && counts[4] && counts[5] && counts[6])) {
        return 30;
    }
    return 0;
}

unsigned char yahtzee(unsigned char counts[]) {
    for (int i = 1; i <= 6; i++) {
        if (counts[i] == 5) {
            return 50;
        }
    }
    return 0;
}

unsigned char hands_score(unsigned char player, unsigned char area) {
    unsigned char counts[7] = {0}; // counts[0] unused, counts[1] to counts[6] for die faces 1-6
    for (int i = 0; i < 5; i++) {
        counts[get_die(i)]++;
    }

    unsigned char score = 0;
    switch (area) {
        case ACE:
        case DEUCE:
        case THREE:
        case FOUR:
        case FIVE:
        case SIX:
            score = sub(area, counts);
            break;
        case CHOICE:
            score = choice(counts);
            break;
        case FOURCARD:
            score = four_card(counts);
            break;
        case FULLHOUSE:
            score = full_house(counts);
            break;
        case SSTRAIGHT:
            score = s_straight(counts);
            break;
        case LSTRAIGHT:
            score = l_straight(counts);
            break;
        case YAHTZEE:
            score = yahtzee(counts);
            break;
        default:
            score = 0;
            break;
    }
    return score;
}

unsigned char* predict(unsigned char player) {
    unsigned char counts[7] = {0}; // counts[0] unused, counts[1] to counts[6] for die faces 1-6
    for (int i = 0; i < 5; i++) {
        counts[get_die(i)]++;
    }

    for (int i = ACE; i < SUBTOTAL; i++) {
        if (!is_done(player, i)) {
            scores[i] = sub(i, counts);
        } else {
            scores[i] = 0;
        }
    }
    scores[CHOICE]   = is_done(player, CHOICE)   ? 0 : choice(counts);
    scores[FOURCARD] = is_done(player, FOURCARD) ? 0 : four_card(counts);
    scores[FULLHOUSE]= is_done(player, FULLHOUSE)? 0 : full_house(counts);
    scores[SSTRAIGHT]= is_done(player, SSTRAIGHT)? 0 : s_straight(counts);
    scores[LSTRAIGHT]= is_done(player, LSTRAIGHT)? 0 : l_straight(counts);
    scores[YAHTZEE]  = is_done(player, YAHTZEE)  ? 0 : yahtzee(counts);
    return scores;
}