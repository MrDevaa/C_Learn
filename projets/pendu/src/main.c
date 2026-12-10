/*
 * Jeu du pendu : devine le mot lettre par lettre avant d'être pendu !
 */
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "aleatoire.h"
#include "saisie.h"

#define ERREURS_MAX 7
#define LONGUEUR_MAX 32

static const char *const MOTS[] = {
    "ORDINATEUR", "PROGRAMME",  "VARIABLE", "POINTEUR", "FONCTION",  "COMPILATEUR",
    "TABLEAU",    "STRUCTURE",  "MEMOIRE",  "CLAVIER",  "BOUCLE",    "CONDITION",
    "FICHIER",    "BIBLIOTHEQUE", "ALGORITHME", "TERMINAL", "DEBOGUEUR", "CARACTERE",
};
#define NB_MOTS (sizeof MOTS / sizeof MOTS[0])

/* Dessins du pendu, du plus léger (0 erreur) au plus complet (7 erreurs). */
static const char *const DESSINS[ERREURS_MAX + 1] = {
    "\n\n\n\n\n_______\n",
    "\n |\n |\n |\n |\n_|_____\n",
    " _____\n |\n |\n |\n |\n_|_____\n",
    " _____\n |   |\n |\n |\n |\n_|_____\n",
    " _____\n |   |\n |   O\n |\n |\n_|_____\n",
    " _____\n |   |\n |   O\n |   |\n |\n_|_____\n",
    " _____\n |   |\n |   O\n |  /|\\\n |\n_|_____\n",
    " _____\n |   |\n |   O\n |  /|\\\n |  / \\\n_|_____\n",
};

/* Affiche le mot avec des '_' pour les lettres pas encore trouvées. */
static void afficher_mot(const char *mot, const bool trouvees[26])
{
    printf("\nMot : ");
    for (size_t i = 0; mot[i] != '\0'; i++) {
        int index = mot[i] - 'A';
        printf("%c ", trouvees[index] ? mot[i] : '_');
    }
    printf("\n");
}

static bool mot_complet(const char *mot, const bool trouvees[26])
{
    for (size_t i = 0; mot[i] != '\0'; i++) {
        if (!trouvees[mot[i] - 'A']) {
            return false;
        }
    }
    return true;
}

/* Retourne true si gagné, false si perdu. *fin_entree = true si EOF. */
static bool jouer_partie(const char *mot, bool *fin_entree)
{
    bool proposees[26] = {false}; /* lettres déjà tapées */
    int erreurs = 0;
    *fin_entree = false;

    while (erreurs < ERREURS_MAX) {
        printf("%s", DESSINS[erreurs]);
        afficher_mot(mot, proposees);

        printf("Lettres essayees : ");
        for (int i = 0; i < 26; i++) {
            if (proposees[i]) {
                printf("%c ", 'A' + i);
            }
        }
        printf("\nErreurs : %d/%d\n", erreurs, ERREURS_MAX);

        char ligne[LONGUEUR_MAX];
        if (!saisie_ligne("Une lettre : ", ligne, sizeof ligne)) {
            *fin_entree = true;
            return false;
        }

        char lettre = (char)toupper((unsigned char)ligne[0]);
        if (lettre < 'A' || lettre > 'Z' || ligne[1] != '\0') {
            printf("Tape UNE seule lettre (A-Z, sans accent).\n");
            continue;
        }
        if (proposees[lettre - 'A']) {
            printf("Tu as deja propose %c.\n", lettre);
            continue;
        }

        proposees[lettre - 'A'] = true;
        if (strchr(mot, lettre) == NULL) {
            printf("Rate, pas de %c dans le mot.\n", lettre);
            erreurs++;
        } else if (mot_complet(mot, proposees)) {
            afficher_mot(mot, proposees);
            return true;
        }
    }

    printf("%s", DESSINS[ERREURS_MAX]);
    return false;
}

int main(void)
{
    aleatoire_initialiser();
    printf("=== LE PENDU ===\n");

    bool rejouer = true;
    while (rejouer) {
        const char *mot = MOTS[aleatoire_entre(0, (int)NB_MOTS - 1)];
        bool fin_entree;

        if (jouer_partie(mot, &fin_entree)) {
            printf("\nGagne ! Le mot etait bien %s.\n", mot);
        } else if (fin_entree) {
            break;
        } else {
            printf("\nPendu ! Le mot etait %s.\n", mot);
        }

        if (!saisie_oui_non("Rejouer ? (o/n) : ", &rejouer)) {
            break;
        }
    }
    return EXIT_SUCCESS;
}
