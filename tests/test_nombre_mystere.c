/* Tests unitaires du nombre mystère (et du générateur aléatoire commun). */
#include <assert.h>
#include <stdio.h>

#include "../projets/nombre_mystere/src/jeu.h"
#include "aleatoire.h"
#include "saisie.h"

int main(void)
{
    assert(jeu_comparer(50, 10) == TROP_PETIT);
    assert(jeu_comparer(50, 90) == TROP_GRAND);
    assert(jeu_comparer(50, 50) == TROUVE);

    /* Les difficultés sont cohérentes */
    assert(NB_DIFFICULTES > 0);
    for (int i = 0; i < NB_DIFFICULTES; i++) {
        assert(DIFFICULTES[i].min < DIFFICULTES[i].max);
        assert(DIFFICULTES[i].essais_max > 0);
    }

    /* Le tirage reste TOUJOURS dans l'intervalle */
    aleatoire_initialiser();
    for (int i = 0; i < 10000; i++) {
        int n = aleatoire_entre(1, 6);
        assert(n >= 1 && n <= 6);
    }

    /* Conversion texte -> entier du module commun */
    long v;
    assert(convertir_entier("42", &v) && v == 42);
    assert(convertir_entier("  -7  ", &v) && v == -7);
    assert(!convertir_entier("12abc", &v));
    assert(!convertir_entier("", &v));
    assert(!convertir_entier("abc", &v));

    printf("test_nombre_mystere : OK\n");
    return 0;
}
