#include "rng.h"
#include <stdlib.h>
#include <time.h>

void init_rng() {
    srand(time(NULL));
}

unsigned char rng6() {
    // Implementation of random number generation from 1 to 6
    return (rand() % 6) + 1;
}
unsigned char rng06() {
    // Implementation of random number generation from 0 to 6
    return rand() % 7;
}
