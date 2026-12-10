/*
 * LEÇON 9 — Découper un programme en plusieurs fichiers (modules)
 *
 * Compiler les 2 fichiers .c ensemble :
 *     gcc -std=c17 -Wall -Wextra main.c geometrie.c -o programme
 *
 * Ou en deux étapes (compilation séparée, ce que fait un Makefile) :
 *     gcc -c main.c        -> main.o
 *     gcc -c geometrie.c   -> geometrie.o
 *     gcc main.o geometrie.o -o programme   (édition de liens)
 */
#include <stdio.h>

#include "geometrie.h" /* "..." = fichier du projet ; <...> = bibliothèque système */

int main(void)
{
    Rectangle r = {.largeur = 4.0, .hauteur = 2.5};

    printf("Rectangle %.1f x %.1f\n", r.largeur, r.hauteur);
    printf("  aire      = %.2f\n", rectangle_aire(r));
    printf("  perimetre = %.2f\n", rectangle_perimetre(r));
    printf("Cercle de rayon 3 : aire = %.2f\n", cercle_aire(3.0));
    return 0;
}
