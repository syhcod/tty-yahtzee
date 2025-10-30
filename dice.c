#include "dice.h"
#include "rng.h"

unsigned char dice[5];
bool chosen[5] = {false, false, false, false, false};
unsigned char count = 3;
bool rolling_mode = false;
bool is_turn_over = false;

void roll() {
    if (count == 0) return; // no rolls left
    rolling();
    count--;
}

void sort() {
    // simple bubble sort
    for (int i = 0; i < 5 - 1; i++) {
        for (int j = i + 1; j < 5; j++) {
            if (!chosen[i] && !chosen[j] && dice[i] > dice[j]) {
                unsigned char temp = dice[i];
                dice[i] = dice[j];
                dice[j] = temp;
            }
        }
    }
}

unsigned char findMode(unsigned char arr[], unsigned char size) {
    unsigned char mode = 0; // Initialize mode to a default value (e.g., 0 if no mode or an error)
    unsigned char maxFrequency = 0;

    for (unsigned char i = 0; i < size; i++) {
        unsigned char currentElement = arr[i];
        unsigned char currentFrequency = 0;

        // Count frequency of the current element
        for (unsigned char j = 0; j < size; j++) {
            if (arr[j] == currentElement) {
                currentFrequency++;
            }
        }

        // Update mode if current element has a higher frequency
        if (currentFrequency > maxFrequency) {
            maxFrequency = currentFrequency;
            mode = currentElement;
        }
    }
    if (mode == 0) {
        mode = arr[0]; // default to first element if no mode found
    }
    return mode;
}

void roll_sort(bool konami) {
    if (rolling_mode) {
        if (count == 0) is_turn_over = true; // no rolls left
        roll();
        if (konami) {
            unsigned char num = (rng6() + 1) / 2;
            unsigned char idx = 1;
            unsigned char val = findMode(dice, 5);
            for (int i = 0; i < 5; i++) {
                if (!chosen[i] && dice[i] != val) {
                    dice[i] = val;
                    num--;
                }
                if (num == 0) break;
            }
        }
        sort();
        rolling_mode = false;
    } else {
        if (!is_turn_over) rolling_mode = true;
    }
    return;
}

void rolling() {
    if (count == 0) return; // no rolls left
    for (int i = 0; i < 5; i++) {
        if (!chosen[i]) dice[i] = rng6();
    }
}

unsigned char get_die(unsigned char index) {
    return dice[index];
}

void choose_die(unsigned char index) {
    chosen[index] = !chosen[index];
}

bool is_chosen(unsigned char index) {
    return chosen[index];
}

unsigned char get_rolls_left() {
    return count;
}

void reset_dice() {
    for (int i = 0; i < 5; i++) {
        chosen[i] = false;
        dice[i] = 0;
    }
    count = 3;
    rolling_mode = false;
    is_turn_over = false;
}

bool is_rolling() {
    return rolling_mode;
}

bool is_turn_finished() {
    return is_turn_over;
}