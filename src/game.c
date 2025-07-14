#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"

static int nombre_mystere;
static int essais;

void initialiser_nombre_mystere() {
    srand(time(NULL));
    nombre_mystere = rand() % 100 + 1;
    essais = 0;
}

int demander_proposition() {
    int proposition;
    printf("Ta proposition : ");
    scanf("%d", &proposition);
    return proposition;
}

int verifier_proposition(int proposition) {
    essais++;
    if (proposition > nombre_mystere) {
        printf("C'est moins.\n");
        return 0;
    } else if (proposition < nombre_mystere) {
        printf("C'est plus.\n");
        return 0;
    } else {
        printf("Bravo ! Tu as trouve en %d essais.\n", essais);
        return 1; 
    }
}
