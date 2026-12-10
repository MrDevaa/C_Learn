#include "jeu.h"

#include <stdio.h>

#include "aleatoire.h"
#include "saisie.h"

const Difficulte DIFFICULTES[] = {
    {"Facile", 1, 50, 10},
    {"Normal", 1, 100, 8},
    {"Difficile", 1, 1000, 10},
};
const int NB_DIFFICULTES = (int)(sizeof DIFFICULTES / sizeof DIFFICULTES[0]);

Comparaison jeu_comparer(int secret, int proposition)
{
    if (proposition < secret) {
        return TROP_PETIT;
    }
    if (proposition > secret) {
        return TROP_GRAND;
    }
    return TROUVE;
}

int jeu_partie(const Difficulte *difficulte)
{
    int secret = aleatoire_entre(difficulte->min, difficulte->max);

    printf("\nJ'ai choisi un nombre entre %d et %d.\n", difficulte->min, difficulte->max);
    printf("Tu as %d essais. Bonne chance !\n\n", difficulte->essais_max);

    for (int essai = 1; essai <= difficulte->essais_max; essai++) {
        char invite[64];
        snprintf(invite, sizeof invite, "Essai %d/%d - ta proposition : ", essai,
                 difficulte->essais_max);

        int proposition;
        if (!saisie_entier(invite, difficulte->min, difficulte->max, &proposition)) {
            return -1;
        }

        switch (jeu_comparer(secret, proposition)) {
        case TROP_PETIT:
            printf("  -> C'est plus !\n");
            break;
        case TROP_GRAND:
            printf("  -> C'est moins !\n");
            break;
        case TROUVE:
            printf("\nBravo ! Tu as trouve %d en %d essai(s).\n", secret, essai);
            return essai;
        }
    }

    printf("\nPerdu... Le nombre mystere etait %d.\n", secret);
    return 0;
}
