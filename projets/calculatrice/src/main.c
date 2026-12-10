/*
 * Calculatrice en ligne de commande.
 * Tapez une expression comme "12 * 3.5" ; "sqrt 16" ; "q" pour quitter.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "calcul.h"
#include "saisie.h"

#define TAILLE_HISTORIQUE 10

static void afficher_aide(void)
{
    printf("Operations : a + b   a - b   a * b   a / b   a %% b   a ^ b\n");
    printf("Racine     : sqrt 16\n");
    printf("Commandes  : h (historique)  ? (aide)  q (quitter)\n");
}

int main(void)
{
    double historique[TAILLE_HISTORIQUE];
    int nb_resultats = 0;
    char ligne[256];

    printf("=== CALCULATRICE ===\n");
    afficher_aide();

    while (saisie_ligne("\n> ", ligne, sizeof ligne)) {
        if (strcmp(ligne, "q") == 0) {
            break;
        }
        if (strcmp(ligne, "?") == 0) {
            afficher_aide();
            continue;
        }
        if (strcmp(ligne, "h") == 0) {
            if (nb_resultats == 0) {
                printf("Historique vide.\n");
            }
            int premier = nb_resultats > TAILLE_HISTORIQUE ? nb_resultats - TAILLE_HISTORIQUE : 0;
            for (int i = premier; i < nb_resultats; i++) {
                printf("  #%d = %g\n", i + 1, historique[i % TAILLE_HISTORIQUE]);
            }
            continue;
        }

        double resultat = 0.0;
        CalculStatut statut;
        double valeur;

        if (strncmp(ligne, "sqrt", 4) == 0 && sscanf(ligne + 4, "%lf", &valeur) == 1) {
            statut = racine_carree(valeur, &resultat);
        } else {
            statut = evaluer_expression(ligne, &resultat);
        }

        if (statut == CALCUL_OK) {
            printf("= %g\n", resultat);
            /* tableau "circulaire" : on écrase les plus anciens */
            historique[nb_resultats % TAILLE_HISTORIQUE] = resultat;
            nb_resultats++;
        } else {
            printf("%s\n", calcul_message(statut));
        }
    }

    printf("Au revoir !\n");
    return EXIT_SUCCESS;
}
