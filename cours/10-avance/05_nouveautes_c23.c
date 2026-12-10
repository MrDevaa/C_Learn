/*
 * LEÇON 10.5 — Les nouveautés de C23 (la norme actuelle du C)
 *
 * Nécessite GCC 14+ ou Clang 18+ :
 *     gcc -std=c23 -Wall -Wextra 05_nouveautes_c23.c -o c23
 * (GCC 15 utilise même C23 par défaut.)
 */
#include <stdio.h>

/* [[nodiscard]] : avertissement si on ignore la valeur de retour */
[[nodiscard]] static int calcul_important(int x)
{
    return x * 2;
}

/* [[maybe_unused]] : pas d'avertissement si le paramètre n'est pas utilisé */
static void journal([[maybe_unused]] const char *message)
{
}

int main(void)
{
    /* 1) bool, true, false sont des mots-clés : plus besoin de <stdbool.h> */
    bool actif = true;

    /* 2) nullptr : un "pointeur nul" typé, plus sûr que NULL */
    int *p = nullptr;

    /* 3) constexpr : une vraie constante connue à la compilation */
    constexpr int TAILLE = 5;
    int tableau[TAILLE] = {}; /* 4) {} : initialisation à zéro (avant : {0}) */

    /* 5) Littéraux binaires et séparateurs de chiffres */
    int masque = 0b1010'1010;
    long million = 1'000'000;

    /* 6) typeof et auto (déduction de type) */
    typeof(million) copie = million;
    auto double_valeur = 3.5; /* le type double est déduit */

    /* 7) static_assert sans message, vérifié à la compilation */
    static_assert(sizeof(int) >= 4);

    int r = calcul_important(21);
    journal("ok");

    printf("actif=%d  p=%s  tableau[4]=%d\n", actif, p == nullptr ? "nullptr" : "?", tableau[4]);
    printf("masque=%d  million=%ld  copie=%ld  double=%.1f  r=%d\n", masque, million, copie,
           double_valeur, r);
    printf("__STDC_VERSION__ = %ld\n", __STDC_VERSION__);
    return 0;
}
