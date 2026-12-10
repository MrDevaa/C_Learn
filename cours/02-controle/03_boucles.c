/*
 * LEÇON 2.3 — Les boucles : for, while, do...while, break, continue
 */
#include <stdio.h>

int main(void)
{
    /* --- for : quand on connaît le nombre de tours --- */
    printf("for : ");
    for (int i = 1; i <= 5; i++) { /* i n'existe QUE dans la boucle (bonne pratique) */
        printf("%d ", i);
    }
    printf("\n");

    /* --- while : tant que la condition est vraie --- */
    int n = 1000;
    int etapes = 0;
    while (n > 1) {
        n /= 2;
        etapes++;
    }
    printf("while : 1000 se divise %d fois par 2 avant d'atteindre 1\n", etapes);

    /* --- do...while : le corps s'exécute AU MOINS une fois --- */
    int compte = 10;
    do {
        printf("do-while : compte = %d\n", compte);
        compte++;
    } while (compte < 5); /* faux dès le départ, mais on est passé une fois */

    /* --- break : sortir immédiatement de la boucle --- */
    for (int i = 1; i <= 100; i++) {
        if (i * i > 50) {
            printf("break : premier carre > 50 : %d^2 = %d\n", i, i * i);
            break;
        }
    }

    /* --- continue : passer directement au tour suivant --- */
    printf("continue (nombres impairs) : ");
    for (int i = 1; i <= 10; i++) {
        if (i % 2 == 0) {
            continue;
        }
        printf("%d ", i);
    }
    printf("\n");

    /* --- Boucles imbriquées : un triangle d'étoiles --- */
    for (int ligne = 1; ligne <= 4; ligne++) {
        for (int e = 0; e < ligne; e++) {
            printf("*");
        }
        printf("\n");
    }

    /* Boucle infinie volontaire : for (;;) { ... break; }  ou  while (1) { ... } */
    return 0;
}
