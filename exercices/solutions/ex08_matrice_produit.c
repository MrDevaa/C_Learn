/* Exercice 8 — Produit de deux matrices 2x3 et 3x2, allouées dynamiquement
   en UN seul bloc (bonne pratique : 1 malloc = 1 free). */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    size_t lignes, colonnes;
    double *valeurs; /* valeurs[l * colonnes + c] */
} Matrice;

static int matrice_creer(Matrice *m, size_t lignes, size_t colonnes)
{
    m->lignes = lignes;
    m->colonnes = colonnes;
    m->valeurs = calloc(lignes * colonnes, sizeof *m->valeurs);
    return m->valeurs != NULL;
}

static double *case_(const Matrice *m, size_t l, size_t c)
{
    return &m->valeurs[l * m->colonnes + c];
}

static void matrice_afficher(const Matrice *m)
{
    for (size_t l = 0; l < m->lignes; l++) {
        for (size_t c = 0; c < m->colonnes; c++) {
            printf("%7.1f", *case_(m, l, c));
        }
        printf("\n");
    }
}

int main(void)
{
    Matrice a = {0}, b = {0}, p = {0}; /* valeurs = NULL : free() reste sûr */
    if (!matrice_creer(&a, 2, 3) || !matrice_creer(&b, 3, 2) || !matrice_creer(&p, 2, 2)) {
        fprintf(stderr, "Memoire insuffisante\n");
        free(a.valeurs); /* on libère ce qui a réussi */
        free(b.valeurs);
        free(p.valeurs);
        return EXIT_FAILURE;
    }

    double va[] = {1, 2, 3, 4, 5, 6};
    double vb[] = {7, 8, 9, 10, 11, 12};
    for (size_t i = 0; i < 6; i++) {
        a.valeurs[i] = va[i];
        b.valeurs[i] = vb[i];
    }

    /* p[l][c] = somme sur k de a[l][k] * b[k][c] */
    for (size_t l = 0; l < p.lignes; l++) {
        for (size_t c = 0; c < p.colonnes; c++) {
            double somme = 0.0;
            for (size_t k = 0; k < a.colonnes; k++) {
                somme += *case_(&a, l, k) * *case_(&b, k, c);
            }
            *case_(&p, l, c) = somme;
        }
    }

    printf("A x B =\n");
    matrice_afficher(&p); /* attendu : 58 64 / 139 154 */

    free(a.valeurs);
    free(b.valeurs);
    free(p.valeurs);
    return EXIT_SUCCESS;
}
