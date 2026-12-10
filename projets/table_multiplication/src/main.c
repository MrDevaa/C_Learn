/*
 * Table de multiplication — afficher les tables et s'entraîner avec un quiz.
 */
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "aleatoire.h"
#include "saisie.h"

#define MAX_TABLE 12

static void afficher_une_table(int n)
{
    printf("\n--- Table de %d ---\n", n);
    for (int i = 1; i <= 10; i++) {
        printf("%2d x %2d = %3d\n", n, i, n * i);
    }
}

static void afficher_grille(void)
{
    printf("\n    |");
    for (int c = 1; c <= 10; c++) {
        printf("%4d", c);
    }
    printf("\n----+");
    for (int c = 1; c <= 10; c++) {
        printf("----");
    }
    printf("\n");

    for (int l = 1; l <= 10; l++) {
        printf("%3d |", l);
        for (int c = 1; c <= 10; c++) {
            printf("%4d", l * c);
        }
        printf("\n");
    }
}

/* Quiz : retourne false si l'entrée clavier est fermée. */
static bool quiz(int table, int nb_questions)
{
    int bonnes = 0;
    time_t debut = time(NULL);

    for (int q = 1; q <= nb_questions; q++) {
        /* table == 0 signifie "toutes les tables mélangées" */
        int a = (table == 0) ? aleatoire_entre(2, MAX_TABLE) : table;
        int b = aleatoire_entre(1, 10);

        char invite[48];
        snprintf(invite, sizeof invite, "Question %d/%d : %d x %d = ", q, nb_questions, a, b);

        int reponse;
        if (!saisie_entier(invite, 0, 10000, &reponse)) {
            return false;
        }
        if (reponse == a * b) {
            printf("  Correct !\n");
            bonnes++;
        } else {
            printf("  Faux, la bonne reponse etait %d.\n", a * b);
        }
    }

    double duree = difftime(time(NULL), debut);
    int pourcentage = bonnes * 100 / nb_questions;

    printf("\nResultat : %d/%d (%d%%) en %.0f secondes.\n", bonnes, nb_questions, pourcentage,
           duree);
    if (pourcentage == 100) {
        printf("Parfait, bravo !\n");
    } else if (pourcentage >= 70) {
        printf("Tres bien, continue comme ca !\n");
    } else {
        printf("Encore un peu d'entrainement et ce sera bon !\n");
    }
    return true;
}

int main(void)
{
    aleatoire_initialiser();

    for (;;) {
        printf("\n=== TABLES DE MULTIPLICATION ===\n");
        printf("1. Afficher une table\n");
        printf("2. Afficher la grille complete (1 a 10)\n");
        printf("3. Quiz sur une table\n");
        printf("4. Quiz toutes tables melangees\n");
        printf("0. Quitter\n");

        int choix;
        if (!saisie_entier("Ton choix : ", 0, 4, &choix) || choix == 0) {
            break;
        }

        int table = 0;
        switch (choix) {
        case 1:
            if (!saisie_entier("Quelle table (1-12) ? ", 1, MAX_TABLE, &table)) {
                return EXIT_SUCCESS;
            }
            afficher_une_table(table);
            break;
        case 2:
            afficher_grille();
            break;
        case 3:
            if (!saisie_entier("Quelle table (1-12) ? ", 1, MAX_TABLE, &table)) {
                return EXIT_SUCCESS;
            }
            if (!quiz(table, 10)) {
                return EXIT_SUCCESS;
            }
            break;
        case 4:
            if (!quiz(0, 10)) {
                return EXIT_SUCCESS;
            }
            break;
        default:
            break;
        }
    }

    printf("Au revoir !\n");
    return EXIT_SUCCESS;
}
