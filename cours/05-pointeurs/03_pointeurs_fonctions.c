/*
 * LEÇON 5.3 — Pointeurs de fonctions (et qsort)
 *
 * Une fonction a elle aussi une adresse : on peut la stocker dans une variable
 * et la passer en paramètre. C'est la base des "callbacks".
 */
#include <stdio.h>
#include <stdlib.h>

static int addition(int a, int b)
{
    return a + b;
}

static int multiplication(int a, int b)
{
    return a * b;
}

/* typedef rend la syntaxe plus lisible : Operation = "pointeur vers une
   fonction qui prend deux int et renvoie un int" */
typedef int (*Operation)(int, int);

static int appliquer(Operation op, int a, int b)
{
    return op(a, b);
}

/* Fonction de comparaison pour qsort : négatif si a < b, 0 si égal, positif sinon */
static int comparer_croissant(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y); /* évite le débordement possible de x - y */
}

static int comparer_decroissant(const void *a, const void *b)
{
    return comparer_croissant(b, a);
}

static void afficher(const int *t, size_t n)
{
    for (size_t i = 0; i < n; i++) {
        printf("%d ", t[i]);
    }
    printf("\n");
}

int main(void)
{
    printf("appliquer(addition, 3, 4) = %d\n", appliquer(addition, 3, 4));
    printf("appliquer(multiplication, 3, 4) = %d\n", appliquer(multiplication, 3, 4));

    /* Tableau de pointeurs de fonctions : un mini "menu" */
    Operation operations[] = {addition, multiplication};
    const char *noms[] = {"addition", "multiplication"};
    for (size_t i = 0; i < 2; i++) {
        printf("%s(6, 7) = %d\n", noms[i], operations[i](6, 7));
    }

    /* qsort (bibliothèque standard) trie n'importe quoi grâce à un callback */
    int nombres[] = {42, 7, 19, 3, 88, 1, 56};
    size_t n = sizeof nombres / sizeof nombres[0];

    qsort(nombres, n, sizeof nombres[0], comparer_croissant);
    printf("\nTri croissant   : ");
    afficher(nombres, n);

    qsort(nombres, n, sizeof nombres[0], comparer_decroissant);
    printf("Tri decroissant : ");
    afficher(nombres, n);
    return 0;
}
