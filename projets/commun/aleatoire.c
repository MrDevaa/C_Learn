#include "aleatoire.h"

#include <stdlib.h>
#include <time.h>

void aleatoire_initialiser(void)
{
    srand((unsigned int)time(NULL));
}

int aleatoire_entre(int min, int max)
{
    if (max < min) {
        int tmp = min;
        min = max;
        max = tmp;
    }
    /* rand() % n est légèrement biaisé, mais c'est sans importance pour un jeu. */
    return min + rand() % (max - min + 1);
}
