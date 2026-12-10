/*
 * LEÇON 6.1 — Allocation dynamique : malloc, calloc, free
 *
 * Deux zones de mémoire :
 *  - la PILE (stack) : variables locales, automatiques, de taille connue à la
 *    compilation, libérées à la fin du bloc. Petite (quelques Mo).
 *  - le TAS (heap) : mémoire demandée PENDANT l'exécution avec malloc, de
 *    taille quelconque. C'est À VOUS de la libérer avec free.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Renvoie une COPIE d'une chaîne, allouée sur le tas.
   L'appelant devra faire free() sur le résultat. (strdup est standard en C23) */
static char *dupliquer(const char *source)
{
    size_t taille = strlen(source) + 1; /* +1 pour le '\0' */
    char *copie = malloc(taille);
    if (copie == NULL) {
        return NULL;
    }
    memcpy(copie, source, taille);
    return copie;
}

int main(void)
{
    /* Demander à l'utilisateur la taille (ici fixée pour l'exemple) */
    size_t n = 10;

    /* 1) malloc : réserve n * sizeof(int) octets (contenu NON initialisé).
          Bonne pratique : sizeof *tableau (et non sizeof(int)) -> reste juste
          même si on change le type du pointeur. */
    int *tableau = malloc(n * sizeof *tableau);

    /* 2) TOUJOURS vérifier le résultat : malloc renvoie NULL si échec */
    if (tableau == NULL) {
        fprintf(stderr, "Erreur : memoire insuffisante\n");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < n; i++) {
        tableau[i] = (int)(i * i);
    }
    printf("tableau[9] = %d\n", tableau[9]);

    /* 3) free : rend la mémoire. Puis on met le pointeur à NULL pour éviter
          de l'utiliser par erreur (use-after-free) ou de le libérer deux fois. */
    free(tableau);
    tableau = NULL;

    /* calloc : comme malloc mais met tout à zéro, et vérifie le débordement de n * taille */
    double *zeros = calloc(n, sizeof *zeros);
    if (zeros == NULL) {
        return EXIT_FAILURE;
    }
    printf("zeros[5] = %.1f\n", zeros[5]);
    free(zeros);

    char *copie = dupliquer("Bonjour le tas !");
    if (copie != NULL) {
        printf("%s\n", copie);
        free(copie);
    }

    return EXIT_SUCCESS;
}

/*
 * LES 4 ERREURS CLASSIQUES (détectables avec -fsanitize=address ou valgrind)
 * 1. Fuite mémoire     : oublier free -> la mémoire n'est jamais rendue.
 * 2. Use-after-free    : utiliser un pointeur après free.
 * 3. Double free       : appeler free deux fois sur le même pointeur.
 * 4. Débordement       : écrire au-delà de la taille allouée.
 *
 * RÈGLE : à chaque malloc/calloc/realloc correspond exactement UN free.
 */
