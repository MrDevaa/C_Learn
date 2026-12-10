/*
 * Pierre - Feuille - Ciseaux contre l'ordinateur, en plusieurs manches.
 */
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "aleatoire.h"
#include "regles.h"
#include "saisie.h"

int main(void)
{
    aleatoire_initialiser();
    printf("=== PIERRE - FEUILLE - CISEAUX ===\n");

    int manches_gagnantes;
    if (!saisie_entier("En combien de manches gagnantes (1-5) ? ", 1, 5, &manches_gagnantes)) {
        return EXIT_SUCCESS;
    }

    int score_joueur = 0, score_ordi = 0;

    while (score_joueur < manches_gagnantes && score_ordi < manches_gagnantes) {
        printf("\n1. Pierre   2. Feuille   3. Ciseaux\n");
        int choix;
        if (!saisie_entier("Ton coup : ", 1, 3, &choix)) {
            return EXIT_SUCCESS;
        }

        Coup joueur = (Coup)(choix - 1);
        Coup ordi = (Coup)aleatoire_entre(0, NB_COUPS - 1);
        printf("Toi : %s  |  Ordinateur : %s\n", nom_coup(joueur), nom_coup(ordi));

        switch (comparer_coups(joueur, ordi)) {
        case VICTOIRE:
            printf("-> Tu gagnes la manche !\n");
            score_joueur++;
            break;
        case DEFAITE:
            printf("-> L'ordinateur gagne la manche.\n");
            score_ordi++;
            break;
        case EGALITE:
            printf("-> Egalite.\n");
            break;
        }
        printf("Score : toi %d - %d ordinateur\n", score_joueur, score_ordi);
    }

    printf("\n%s\n", score_joueur > score_ordi ? "VICTOIRE ! Bien joue."
                                                : "DEFAITE... Retente ta chance !");
    return EXIT_SUCCESS;
}
