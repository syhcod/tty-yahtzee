/*dice.h*/
#ifndef DICE
#define DICE

#include <stdbool.h>
// rolls 5 dice (values 1-6)
void roll();          

// sorts the dice in ascending order
void sort();          

// rolls and then sorts the dice
void roll_sort(bool konami);     

// rolls 5 dice (values 0-6)
void rolling();       

// returns the value of the die at the given index (0-4)
unsigned char get_die(unsigned char index); 

 // marks the die at the given index (0-4) as chosen
void choose_die(unsigned char index);  

// returns true if the die at the given index is chosen
bool is_chosen(unsigned char index);    

// returns the number of rolls left in the current turn
unsigned char get_rolls_left();        

// resets all dice and chosen status
void reset_dice();             

// returns true if currently in rolling mode
bool is_rolling();

// returns true if the current turn is finished
bool is_turn_finished();

#endif /* dice.h */