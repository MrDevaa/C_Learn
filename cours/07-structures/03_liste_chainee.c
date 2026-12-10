/*
 * LEÇON 7.3 — Structure auto-référencée : la liste chaînée
 *
 *   tete -> [3 | *] -> [7 | *] -> [12 | NULL]
 *
 * Chaque "maillon" contient une valeur et un pointeur vers le suivant.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Maillon {
    int valeur;
    struct Maillon *suivant; /* ici "struct Maillon" car le typedef n'existe pas encore */
} Maillon;

/* Ajoute au début. On passe Maillon** car on modifie la tête de liste. */
static int ajouter_debut(Maillon **tete, int valeur)
{
    Maillon *nouveau = malloc(sizeof *nouveau);
    if (nouveau == NULL) {
        return 0;
    }
    nouveau->valeur = valeur;
    nouveau->suivant = *tete;
    *tete = nouveau;
    return 1;
}

static void afficher(const Maillon *m)
{
    for (; m != NULL; m = m->suivant) {
        printf("%d -> ", m->valeur);
    }
    printf("NULL\n");
}

/* Supprime le premier maillon contenant `valeur`. */
static void supprimer(Maillon **tete, int valeur)
{
    for (Maillon **courant = tete; *courant != NULL; courant = &(*courant)->suivant) {
        if ((*courant)->valeur == valeur) {
            Maillon *a_supprimer = *courant;
            *courant = a_supprimer->suivant;
            free(a_supprimer);
            return;
        }
    }
}

static void liberer(Maillon *m)
{
    while (m != NULL) {
        Maillon *suivant = m->suivant; /* on sauvegarde AVANT de libérer */
        free(m);
        m = suivant;
    }
}

int main(void)
{
    Maillon *liste = NULL; /* liste vide */

    for (int i = 5; i >= 1; i--) {
        if (!ajouter_debut(&liste, i * 10)) {
            liberer(liste);
            return EXIT_FAILURE;
        }
    }
    afficher(liste);

    supprimer(&liste, 30);
    printf("Apres suppression de 30 : ");
    afficher(liste);

    liberer(liste);
    return EXIT_SUCCESS;
}
