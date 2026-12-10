/*
 * Morpion — affichage et déroulement de la partie.
 */
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "morpion.h"
#include "saisie.h"

static void afficher_plateau(const Plateau *p)
{
    printf("\n");
    for (int l = 0; l < TAILLE; l++) {
        printf("   ");
        for (int c = 0; c < TAILLE; c++) {
            char symbole = p->cases[l][c];
            /* Case vide : on affiche son numéro pour aider le joueur */
            if (symbole == VIDE) {
                printf(" %d ", l * TAILLE + c + 1);
            } else {
                printf(" %c ", symbole);
            }
            if (c < TAILLE - 1) {
                printf("|");
            }
        }
        printf("\n");
        if (l < TAILLE - 1) {
            printf("   ---+---+---\n");
        }
    }
    printf("\n");
}

/* Joue une partie. Retourne 'X', 'O', VIDE (match nul) ou 0 si EOF. */
static char jouer_partie(bool contre_ordinateur)
{
    Plateau plateau;
    plateau_initialiser(&plateau);
    char joueur = 'X';

    for (;;) {
        afficher_plateau(&plateau);

        if (contre_ordinateur && joueur == 'O') {
            int coup = ia_choisir_coup(&plateau, 'O');
            plateau_jouer(&plateau, coup, 'O');
            printf("L'ordinateur joue en case %d.\n", coup);
        } else {
            char invite[48];
            snprintf(invite, sizeof invite, "Joueur %c, choisis une case (1-9) : ", joueur);
            int numero;
            if (!saisie_entier(invite, 1, 9, &numero)) {
                return 0;
            }
            if (!plateau_jouer(&plateau, numero, joueur)) {
                printf("Cette case est deja prise !\n");
                continue; /* même joueur, on recommence */
            }
        }

        char gagnant = plateau_gagnant(&plateau);
        if (gagnant != VIDE || plateau_plein(&plateau)) {
            afficher_plateau(&plateau);
            return gagnant;
        }
        joueur = (joueur == 'X') ? 'O' : 'X';
    }
}

int main(void)
{
    printf("=== MORPION ===\n");
    printf("1. Deux joueurs\n");
    printf("2. Contre l'ordinateur\n");

    int mode;
    if (!saisie_entier("Ton choix : ", 1, 2, &mode)) {
        return EXIT_SUCCESS;
    }

    int score_x = 0, score_o = 0, nuls = 0;
    bool rejouer = true;

    while (rejouer) {
        char resultat = jouer_partie(mode == 2);
        if (resultat == 0) {
            break;
        }
        if (resultat == 'X') {
            score_x++;
            printf("Le joueur X gagne !\n");
        } else if (resultat == 'O') {
            score_o++;
            printf("%s gagne !\n", mode == 2 ? "L'ordinateur" : "Le joueur O");
        } else {
            nuls++;
            printf("Match nul !\n");
        }
        printf("Score -> X : %d | O : %d | nuls : %d\n", score_x, score_o, nuls);

        if (!saisie_oui_non("Rejouer ? (o/n) : ", &rejouer)) {
            break;
        }
    }
    return EXIT_SUCCESS;
}
