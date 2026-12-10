/*
 * LEÇON 5.2 — Pointeurs et tableaux, arithmétique des pointeurs
 */
#include <stddef.h>
#include <stdio.h>

/* Un paramètre "int t[]" est en réalité un pointeur "int *t". */
static int somme(const int *t, size_t taille)
{
    int total = 0;
    for (size_t i = 0; i < taille; i++) {
        total += t[i]; /* t[i] est exactement *(t + i) */
    }
    return total;
}

/* Inverser un tableau avec deux pointeurs qui se rejoignent */
static void inverser(int *debut, size_t taille)
{
    if (taille == 0) {
        return;
    }
    int *fin = debut + taille - 1;
    while (debut < fin) {
        int tmp = *debut;
        *debut = *fin;
        *fin = tmp;
        debut++;
        fin--;
    }
}

int main(void)
{
    int t[5] = {10, 20, 30, 40, 50};

    /* Le nom d'un tableau se convertit en pointeur vers son premier élément */
    int *p = t; /* équivaut à &t[0] */

    printf("t[0] = %d, *p = %d\n", t[0], *p);
    printf("t[2] = %d, *(p + 2) = %d\n", t[2], *(p + 2));

    /* p + 1 avance d'UN ÉLÉMENT (ici 4 octets pour un int), pas d'un octet */
    printf("p     = %p\n", (void *)p);
    printf("p + 1 = %p\n", (void *)(p + 1));

    /* Parcours avec un pointeur */
    printf("Parcours : ");
    for (const int *q = t; q < t + 5; q++) {
        printf("%d ", *q);
    }
    printf("\n");

    printf("Somme = %d\n", somme(t, 5));

    inverser(t, 5);
    printf("Inverse : ");
    for (size_t i = 0; i < 5; i++) {
        printf("%d ", t[i]);
    }
    printf("\n");

    /* Différence de deux pointeurs = nombre d'éléments entre eux (ptrdiff_t, %td) */
    printf("Distance entre &t[4] et &t[1] : %td elements\n", &t[4] - &t[1]);
    return 0;
}
