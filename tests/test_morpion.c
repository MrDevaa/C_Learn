/* Tests unitaires de la logique du morpion. */
#include <assert.h>
#include <stdio.h>

#include "../projets/morpion/src/morpion.h"

int main(void)
{
    Plateau p;

    /* Un plateau neuf : pas de gagnant, pas plein */
    plateau_initialiser(&p);
    assert(plateau_gagnant(&p) == VIDE);
    assert(!plateau_plein(&p));

    /* Coups invalides */
    assert(!plateau_jouer(&p, 0, 'X'));
    assert(!plateau_jouer(&p, 10, 'X'));
    assert(plateau_jouer(&p, 5, 'X'));
    assert(!plateau_jouer(&p, 5, 'O')); /* case déjà prise */

    /* Victoire en ligne */
    plateau_initialiser(&p);
    plateau_jouer(&p, 1, 'X');
    plateau_jouer(&p, 2, 'X');
    plateau_jouer(&p, 3, 'X');
    assert(plateau_gagnant(&p) == 'X');

    /* Victoire en diagonale */
    plateau_initialiser(&p);
    plateau_jouer(&p, 3, 'O');
    plateau_jouer(&p, 5, 'O');
    plateau_jouer(&p, 7, 'O');
    assert(plateau_gagnant(&p) == 'O');

    /* L'IA gagne quand elle peut (O en 1 et 2 -> doit jouer 3) */
    plateau_initialiser(&p);
    plateau_jouer(&p, 1, 'O');
    plateau_jouer(&p, 2, 'O');
    plateau_jouer(&p, 5, 'X');
    plateau_jouer(&p, 9, 'X');
    assert(ia_choisir_coup(&p, 'O') == 3);

    /* L'IA bloque l'adversaire (X en 1 et 5 -> doit jouer 9) */
    plateau_initialiser(&p);
    plateau_jouer(&p, 1, 'X');
    plateau_jouer(&p, 5, 'X');
    plateau_jouer(&p, 2, 'O');
    assert(ia_choisir_coup(&p, 'O') == 9);

    /* Plateau vide : l'IA prend le centre */
    plateau_initialiser(&p);
    assert(ia_choisir_coup(&p, 'O') == 5);

    /* Match nul : X O X / X O O / O X X */
    plateau_initialiser(&p);
    const char *partie = "XOXXOOOXX";
    for (int i = 0; i < 9; i++) {
        plateau_jouer(&p, i + 1, partie[i]);
    }
    assert(plateau_plein(&p));
    assert(plateau_gagnant(&p) == VIDE);

    printf("test_morpion : OK\n");
    return 0;
}
