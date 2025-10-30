/* rng.h */
#ifndef RNG
#define RNG

unsigned char rng6();    // returns a random number from 1 to 6
unsigned char rng06();   // returns a random number from 0 to 6
void init_rng();     // initializes the random number generator

#endif    /* rng.h */