#define _CRT_RAND_S
#include "random.h"
#include <stdlib.h>

// Windows nam da nahodne cislo. Vysledok je od 0 po limit - 1.
int randomBelow(int limit) {
    unsigned int number;
    if (rand_s(&number) != 0) {
        return rand() % limit;
    }
    return (int)(number % limit);
}
