/*
 * Nombre mystère — point d'entrée du programme.
 * main.c ne s'occupe que du menu et de l'enchaînement des parties.
 */
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "aleatoire.h"
#include "jeu.h"
#include "saisie.h"

static void afficher_menu(void)
{
    printf("\n=== Choisis une difficulte ===\n");
    for (int i = 0; i < NB_DIFFICULTES; i++) {
        const Difficulte *d = &DIFFICULTES[i];
        printf("  %d. %-10s (entre %d et %d, %d essais)\n", i + 1, d->nom, d->min, d->max,
               d->essais_max);
    }
}

int main(void)
{
    aleatoire_initialiser();

    printf("*************************************\n");
    printf("*   Bienvenue au NOMBRE MYSTERE !   *\n");
    printf("*************************************\n");

    int meilleur_score = 0; /* 0 = pas encore de victoire */
    bool rejouer = true;

    while (rejouer) {
        afficher_menu();
        int choix;
        if (!saisie_entier("Ton choix : ", 1, NB_DIFFICULTES, &choix)) {
            break;
        }

        int resultat = jeu_partie(&DIFFICULTES[choix - 1]);
        if (resultat < 0) {
            break; /* entrée fermée */
        }
        if (resultat > 0 && (meilleur_score == 0 || resultat < meilleur_score)) {
            meilleur_score = resultat;
            printf("Nouveau record : %d essai(s) !\n", meilleur_score);
        }

        if (!saisie_oui_non("\nRejouer ? (o/n) : ", &rejouer)) {
            break;
        }
    }

    printf("\nMerci d'avoir joue ! A bientot.\n");
    return EXIT_SUCCESS;
}
