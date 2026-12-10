/*
 * LEÇON 10.1 — Le préprocesseur : #define, macros, compilation conditionnelle
 *
 * Le préprocesseur modifie le TEXTE du code AVANT la compilation.
 * Pour voir le résultat : gcc -E 01_preprocesseur.c
 */
#include <stdio.h>

/* Constante (préférez souvent "static const" ou un enum, qui ont un type) */
#define TAILLE_MAX 100

/* Macro avec paramètres : TOUJOURS des parenthèses autour de chaque paramètre
   ET autour du tout, sinon CARRE(1 + 2) donnerait 1 + 2 * 1 + 2 = 5 ! */
#define CARRE(x) ((x) * (x))

/* Macro multi-instructions : on l'entoure de do { ... } while (0) */
#define AFFICHER_VARIABLE(v)                                                                       \
    do {                                                                                           \
        printf(#v " = %d\n", (v)); /* #v transforme le nom en texte */                            \
    } while (0)

/* Nombre d'éléments d'un tableau (classique) */
#define TAILLE_TABLEAU(t) (sizeof(t) / sizeof((t)[0]))

/* Une fonction "static inline" est souvent MEILLEURE qu'une macro :
   vérification des types, pas de double évaluation. */
static inline int carre_fonction(int x)
{
    return x * x;
}

int main(void)
{
    int a = 5;
    printf("TAILLE_MAX = %d\n", TAILLE_MAX);
    printf("CARRE(1 + 2) = %d\n", CARRE(1 + 2));
    printf("carre_fonction(1 + 2) = %d\n", carre_fonction(1 + 2));
    AFFICHER_VARIABLE(a);

    int t[] = {1, 2, 3, 4, 5, 6, 7};
    printf("Le tableau contient %zu elements\n", TAILLE_TABLEAU(t));

    /* Macros prédéfinies utiles */
    printf("Fichier %s, ligne %d, fonction %s\n", __FILE__, __LINE__, __func__);
    printf("Compile le %s a %s\n", __DATE__, __TIME__);
    printf("Version du standard C : %ld\n", __STDC_VERSION__);

    /* Compilation conditionnelle : code différent selon le système */
#if defined(_WIN32)
    printf("Systeme : Windows\n");
#elif defined(__APPLE__)
    printf("Systeme : macOS\n");
#elif defined(__linux__)
    printf("Systeme : Linux\n");
#else
    printf("Systeme : autre\n");
#endif

    /* Mode debug : NDEBUG est défini en mode release (make RELEASE=1) */
#ifndef NDEBUG
    printf("[debug] programme compile en mode DEBUG\n");
#endif
    return 0;
}
