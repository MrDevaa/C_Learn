/*
 * LEÇON 1.2 — Variables et types de base
 *
 * Une variable = une case mémoire qui a un TYPE, un NOM et une VALEUR.
 */
#include <inttypes.h> /* PRId32... pour afficher les types de taille fixe */
#include <limits.h>   /* INT_MAX, INT_MIN... */
#include <stdbool.h>  /* bool, true, false (inutile en C23 mais sans danger) */
#include <stdint.h>   /* int32_t, uint8_t... types de taille garantie */
#include <stdio.h>

int main(void)
{
    /* --- Entiers --- */
    int age = 25;              /* entier "naturel" de la machine (souvent 32 bits) */
    long population = 68000000L;
    long long grand = 9000000000LL;
    unsigned int positif = 42u; /* jamais négatif */

    /* --- Réels (nombres à virgule) --- */
    float prix = 19.99f; /* précision ~7 chiffres : à éviter en général */
    double pi = 3.14159265358979; /* ~15 chiffres : le choix par défaut */

    /* --- Caractères --- */
    char lettre = 'A'; /* un char est un petit entier : 'A' vaut 65 */

    /* --- Booléens --- */
    bool est_majeur = age >= 18;

    /* --- Types à taille fixe (bonne pratique quand la taille compte) --- */
    int32_t score = -1500;
    uint8_t octet = 255;

    /* --- Constantes : une valeur qui ne doit pas changer --- */
    const double TVA = 0.20;

    printf("age        = %d\n", age);
    printf("population = %ld\n", population);
    printf("grand      = %lld\n", grand);
    printf("positif    = %u\n", positif);
    printf("prix       = %.2f\n", prix); /* .2 = 2 chiffres après la virgule */
    printf("pi         = %f\n", pi);
    printf("lettre     = %c (code %d)\n", lettre, lettre);
    printf("majeur     = %s\n", est_majeur ? "oui" : "non");
    printf("score      = %" PRId32 "\n", score);
    printf("octet      = %u\n", (unsigned)octet);
    printf("prix TTC   = %.2f\n", prix * (1.0 + TVA));

    /* sizeof donne la taille en octets d'un type (résultat de type size_t -> %zu) */
    printf("\nTailles sur cette machine :\n");
    printf("char=%zu  int=%zu  long=%zu  long long=%zu  double=%zu octets\n",
           sizeof(char), sizeof(int), sizeof(long), sizeof(long long), sizeof(double));
    printf("Un int va de %d a %d\n", INT_MIN, INT_MAX);

    /* BONNE PRATIQUE : toujours initialiser ses variables.
       int x;  printf("%d", x);  -> valeur indéterminée = comportement indéfini ! */
    int compteur = 0;
    compteur = compteur + 1;
    printf("compteur = %d\n", compteur);

    return 0;
}

/*
 * À RETENIR
 * | Type     | printf | Exemple        |
 * |----------|--------|----------------|
 * | int      | %d     | 42             |
 * | unsigned | %u     | 42u            |
 * | long     | %ld    | 42L            |
 * | double   | %f %g  | 3.14           |
 * | char     | %c     | 'A'            |
 * | char*    | %s     | "texte"        |
 * | size_t   | %zu    | sizeof(int)    |
 *
 * Noms de variables : clairs et en snake_case (nombre_essais, pas ne ou x).
 */
