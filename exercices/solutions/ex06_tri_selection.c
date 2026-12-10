/* Exercice 6 — Tri par sélection + recherche dichotomique dans le tableau trié. */
#include <stdio.h>

static void tri_selection(int *t, size_t n)
{
    for (size_t i = 0; i + 1 < n; i++) {
        size_t indice_min = i;
        for (size_t j = i + 1; j < n; j++) {
            if (t[j] < t[indice_min]) {
                indice_min = j;
            }
        }
        int tmp = t[i];
        t[i] = t[indice_min];
        t[indice_min] = tmp;
    }
}

/* Renvoie l'indice de `valeur`, ou -1 si absente. Le tableau DOIT être trié. */
static long recherche_dichotomique(const int *t, size_t n, int valeur)
{
    size_t gauche = 0, droite = n; /* intervalle [gauche, droite[ */
    while (gauche < droite) {
        size_t milieu = gauche + (droite - gauche) / 2; /* évite le débordement */
        if (t[milieu] == valeur) {
            return (long)milieu;
        }
        if (t[milieu] < valeur) {
            gauche = milieu + 1;
        } else {
            droite = milieu;
        }
    }
    return -1;
}

int main(void)
{
    int t[] = {29, 3, 72, 15, 8, 41, 56, 1};
    size_t n = sizeof t / sizeof t[0];

    tri_selection(t, n);
    for (size_t i = 0; i < n; i++) {
        printf("%d ", t[i]);
    }
    printf("\n");

    printf("41 est a l'indice %ld\n", recherche_dichotomique(t, n, 41));
    printf("42 est a l'indice %ld (absent)\n", recherche_dichotomique(t, n, 42));
    return 0;
}
