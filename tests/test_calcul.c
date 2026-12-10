/*
 * Tests unitaires de la calculatrice.
 * Principe : on appelle les fonctions avec des valeurs connues et on VÉRIFIE
 * le résultat avec assert(). Si une vérification échoue, le programme s'arrête
 * en indiquant le fichier et la ligne.
 */
#include <assert.h>
#include <math.h>
#include <stdio.h>

#include "../projets/calculatrice/src/calcul.h"

/* Comparer des double avec == est dangereux (0.1 + 0.2 != 0.3 !) :
   on vérifie qu'ils sont "assez proches". */
static int proche(double a, double b)
{
    return fabs(a - b) < 1e-9;
}

int main(void)
{
    double r = 0.0;

    assert(calculer(2, '+', 3, &r) == CALCUL_OK && proche(r, 5));
    assert(calculer(2, '-', 3, &r) == CALCUL_OK && proche(r, -1));
    assert(calculer(4, '*', 2.5, &r) == CALCUL_OK && proche(r, 10));
    assert(calculer(7, '/', 2, &r) == CALCUL_OK && proche(r, 3.5));
    assert(calculer(7, '%', 3, &r) == CALCUL_OK && proche(r, 1));
    assert(calculer(2, '^', 10, &r) == CALCUL_OK && proche(r, 1024));
    assert(calculer(1, '/', 0, &r) == CALCUL_DIVISION_PAR_ZERO);
    assert(calculer(1, '?', 2, &r) == CALCUL_OPERATEUR_INCONNU);

    assert(racine_carree(16, &r) == CALCUL_OK && proche(r, 4));
    assert(racine_carree(-1, &r) == CALCUL_RACINE_NEGATIVE);

    assert(evaluer_expression("12 * 3.5", &r) == CALCUL_OK && proche(r, 42));
    assert(evaluer_expression("  -5+2 ", &r) == CALCUL_OK && proche(r, -3));
    assert(evaluer_expression("10 - -4", &r) == CALCUL_OK && proche(r, 14));
    assert(evaluer_expression("abc", &r) == CALCUL_ERREUR_SYNTAXE);
    assert(evaluer_expression("3 +", &r) == CALCUL_ERREUR_SYNTAXE);
    assert(evaluer_expression("3 + 4 5", &r) == CALCUL_ERREUR_SYNTAXE);
    assert(evaluer_expression("", &r) == CALCUL_ERREUR_SYNTAXE);

    printf("test_calcul : OK\n");
    return 0;
}
