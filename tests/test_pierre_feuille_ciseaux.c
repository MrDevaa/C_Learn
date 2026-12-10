/* Tests unitaires des règles du pierre-feuille-ciseaux. */
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../projets/pierre_feuille_ciseaux/src/regles.h"

int main(void)
{
    assert(comparer_coups(PIERRE, CISEAUX) == VICTOIRE);
    assert(comparer_coups(FEUILLE, PIERRE) == VICTOIRE);
    assert(comparer_coups(CISEAUX, FEUILLE) == VICTOIRE);

    assert(comparer_coups(CISEAUX, PIERRE) == DEFAITE);
    assert(comparer_coups(PIERRE, FEUILLE) == DEFAITE);
    assert(comparer_coups(FEUILLE, CISEAUX) == DEFAITE);

    for (int c = 0; c < NB_COUPS; c++) {
        assert(comparer_coups((Coup)c, (Coup)c) == EGALITE);
    }

    assert(strcmp(nom_coup(PIERRE), "Pierre") == 0);

    printf("test_pierre_feuille_ciseaux : OK\n");
    return 0;
}
