/* Exercice 3 — PGCD par l'algorithme d'Euclide (version itérative et récursive). */
#include <stdio.h>

static unsigned pgcd_iteratif(unsigned a, unsigned b)
{
    while (b != 0) {
        unsigned reste = a % b;
        a = b;
        b = reste;
    }
    return a;
}

static unsigned pgcd_recursif(unsigned a, unsigned b)
{
    return (b == 0) ? a : pgcd_recursif(b, a % b);
}

int main(void)
{
    unsigned paires[][2] = {{48, 18}, {100, 75}, {17, 5}, {0, 9}};
    for (size_t i = 0; i < sizeof paires / sizeof paires[0]; i++) {
        unsigned a = paires[i][0], b = paires[i][1];
        printf("pgcd(%u, %u) = %u (recursif : %u)\n", a, b, pgcd_iteratif(a, b),
               pgcd_recursif(a, b));
    }
    return 0;
}
