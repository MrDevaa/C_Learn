/*
 * LEÇON 6.2 — Un tableau qui grandit tout seul (realloc)
 *
 * C'est l'équivalent du "vector" du C++ ou de la "list" de Python.
 */
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *donnees;
    size_t taille;   /* éléments utilisés */
    size_t capacite; /* éléments alloués */
} Vecteur;

static void vecteur_init(Vecteur *v)
{
    v->donnees = NULL;
    v->taille = 0;
    v->capacite = 0;
}

static bool vecteur_ajouter(Vecteur *v, int valeur)
{
    if (v->taille == v->capacite) {
        size_t nouvelle = (v->capacite == 0) ? 4 : v->capacite * 2;
        /* PIÈGE : v->donnees = realloc(v->donnees, ...) perdrait l'ancien bloc
           si realloc échoue (il renvoie NULL). On passe par une temporaire. */
        int *tmp = realloc(v->donnees, nouvelle * sizeof *tmp);
        if (tmp == NULL) {
            return false;
        }
        v->donnees = tmp;
        v->capacite = nouvelle;
        printf("  (capacite agrandie a %zu)\n", nouvelle);
    }
    v->donnees[v->taille++] = valeur;
    return true;
}

static void vecteur_liberer(Vecteur *v)
{
    free(v->donnees);
    vecteur_init(v);
}

int main(void)
{
    Vecteur v;
    vecteur_init(&v);

    for (int i = 1; i <= 20; i++) {
        if (!vecteur_ajouter(&v, i * 10)) {
            fprintf(stderr, "Memoire insuffisante\n");
            vecteur_liberer(&v);
            return EXIT_FAILURE;
        }
    }

    printf("%zu elements (capacite %zu) : ", v.taille, v.capacite);
    for (size_t i = 0; i < v.taille; i++) {
        printf("%d ", v.donnees[i]);
    }
    printf("\n");

    vecteur_liberer(&v);
    return EXIT_SUCCESS;
}
