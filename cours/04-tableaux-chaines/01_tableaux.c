/*
 * LEÇON 4.1 — Les tableaux
 *
 * Un tableau = plusieurs valeurs du MÊME type, côte à côte en mémoire.
 * Les indices commencent à 0 : un tableau de 5 cases va de t[0] à t[4].
 */
#include <stdio.h>

#define NB_NOTES 5 /* taille fixe : une constante nommée plutôt qu'un "nombre magique" */

/* On passe TOUJOURS la taille avec le tableau : la fonction ne peut pas la deviner. */
static double moyenne(const int notes[], size_t taille)
{
    if (taille == 0) {
        return 0.0;
    }
    int somme = 0;
    for (size_t i = 0; i < taille; i++) {
        somme += notes[i];
    }
    return (double)somme / (double)taille;
}

static int maximum(const int t[], size_t taille)
{
    int max = t[0];
    for (size_t i = 1; i < taille; i++) {
        if (t[i] > max) {
            max = t[i];
        }
    }
    return max;
}

int main(void)
{
    int notes[NB_NOTES] = {12, 15, 9, 18, 14};

    for (size_t i = 0; i < NB_NOTES; i++) {
        printf("notes[%zu] = %d\n", i, notes[i]);
    }
    printf("Moyenne : %.2f\n", moyenne(notes, NB_NOTES));
    printf("Maximum : %d\n", maximum(notes, NB_NOTES));

    /* Initialisation partielle : le reste est mis à 0 */
    int zeros[10] = {0};
    printf("zeros[9] = %d\n", zeros[9]);

    /* Calculer le nombre d'éléments : sizeof(tableau) / sizeof(un élément).
       ATTENTION : ne fonctionne PAS sur un tableau reçu en paramètre (c'est
       alors un pointeur). */
    int premiers[] = {2, 3, 5, 7, 11, 13};
    size_t nb = sizeof premiers / sizeof premiers[0];
    printf("Il y a %zu nombres premiers dans le tableau.\n", nb);

    /* Modifier un tableau */
    for (size_t i = 0; i < nb; i++) {
        premiers[i] *= 10;
    }
    printf("premiers[2] apres x10 = %d\n", premiers[2]);

    /* DANGER : notes[5] ou notes[-1] = HORS LIMITES.
       Le C ne vérifie RIEN : on lit/écrit n'importe où en mémoire
       (comportement indéfini, plantage, faille de sécurité).
       -> Utilisez -fsanitize=address pour détecter ces erreurs (voir docs). */
    return 0;
}
