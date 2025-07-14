#include <stdio.h>
#include "game.h"

int main() {
    int proposition;
    int gagne = 0;

    printf("Bienvenue dans le jeu du devin !\n");
    printf("Devine le nombre mystere entre 1 et 100.\n");

    initialiser_nombre_mystere();

    while (!gagne) {
        proposition = demander_proposition();
        gagne = verifier_proposition(proposition);
    }

    return 0;
}
