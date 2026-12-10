/*
 * LEÇON 3.3 — La récursivité : une fonction qui s'appelle elle-même
 *
 * Il faut TOUJOURS :
 *   1. un cas de base (qui arrête la récursion),
 *   2. un appel récursif qui se rapproche du cas de base.
 * Sinon : récursion infinie -> "stack overflow" (dépassement de pile).
 */
#include <stdio.h>

static unsigned long long factorielle(unsigned int n)
{
    if (n <= 1) {
        return 1; /* cas de base */
    }
    return n * factorielle(n - 1); /* n! = n * (n-1)! */
}

/* Fibonacci naïf : très lent pour n > 40 car il recalcule tout plein de fois. */
static unsigned long long fibonacci_recursif(unsigned int n)
{
    if (n < 2) {
        return n;
    }
    return fibonacci_recursif(n - 1) + fibonacci_recursif(n - 2);
}

/* Version itérative (boucle) : bien plus rapide. Souvent préférable en C. */
static unsigned long long fibonacci_iteratif(unsigned int n)
{
    unsigned long long a = 0, b = 1;
    for (unsigned int i = 0; i < n; i++) {
        unsigned long long suivant = a + b;
        a = b;
        b = suivant;
    }
    return a;
}

/* Les tours de Hanoï : l'exemple où la récursivité est la plus élégante. */
static void hanoi(int disques, char depart, char arrivee, char intermediaire)
{
    if (disques == 0) {
        return;
    }
    hanoi(disques - 1, depart, intermediaire, arrivee);
    printf("Deplacer le disque %d de %c vers %c\n", disques, depart, arrivee);
    hanoi(disques - 1, intermediaire, arrivee, depart);
}

int main(void)
{
    for (unsigned int i = 0; i <= 10; i++) {
        printf("%2u! = %llu\n", i, factorielle(i));
    }

    printf("\nfib(30) recursif = %llu\n", fibonacci_recursif(30));
    printf("fib(90) iteratif = %llu\n", fibonacci_iteratif(90));

    printf("\nHanoi avec 3 disques :\n");
    hanoi(3, 'A', 'C', 'B');
    return 0;
}
