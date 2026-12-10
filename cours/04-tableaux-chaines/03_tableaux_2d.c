/*
 * LEÇON 4.3 — Tableaux à deux dimensions (matrices, grilles de jeu)
 */
#include <stdio.h>

#define LIGNES 3
#define COLONNES 4

/* Remarque : on ne met pas "const" ici. Avant C23, passer un int[3][4] à un
   paramètre const int[3][4] provoque un avertissement avec -Wpedantic. */
static void afficher_matrice(int m[LIGNES][COLONNES])
{
    for (int l = 0; l < LIGNES; l++) {
        for (int c = 0; c < COLONNES; c++) {
            printf("%4d", m[l][c]);
        }
        printf("\n");
    }
}

int main(void)
{
    int matrice[LIGNES][COLONNES] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12},
    };

    afficher_matrice(matrice);

    /* Somme de chaque ligne */
    for (int l = 0; l < LIGNES; l++) {
        int somme = 0;
        for (int c = 0; c < COLONNES; c++) {
            somme += matrice[l][c];
        }
        printf("Somme ligne %d = %d\n", l, somme);
    }

    /* Une grille de jeu en caractères (comme le morpion) */
    char grille[3][3] = {
        {'X', 'O', 'X'},
        {' ', 'X', 'O'},
        {'O', ' ', 'X'},
    };
    printf("\n");
    for (int l = 0; l < 3; l++) {
        printf(" %c | %c | %c\n", grille[l][0], grille[l][1], grille[l][2]);
        if (l < 2) {
            printf("---+---+---\n");
        }
    }

    /* En mémoire, la matrice est stockée ligne par ligne, d'un seul bloc :
       matrice[1][0] est juste après matrice[0][3]. */
    return 0;
}
