#include "morpion.h"

#include <stddef.h>

void plateau_initialiser(Plateau *p)
{
    for (int l = 0; l < TAILLE; l++) {
        for (int c = 0; c < TAILLE; c++) {
            p->cases[l][c] = VIDE;
        }
    }
}

bool plateau_jouer(Plateau *p, int numero, char symbole)
{
    if (numero < 1 || numero > TAILLE * TAILLE) {
        return false;
    }
    /* Conversion d'un numéro 1..9 en (ligne, colonne) 0..2 */
    int ligne = (numero - 1) / TAILLE;
    int colonne = (numero - 1) % TAILLE;

    if (p->cases[ligne][colonne] != VIDE) {
        return false;
    }
    p->cases[ligne][colonne] = symbole;
    return true;
}

char plateau_gagnant(const Plateau *p)
{
    /* Les 8 alignements possibles, en numéros de case 1..9 */
    static const int LIGNES[8][3] = {
        {1, 2, 3}, {4, 5, 6}, {7, 8, 9}, /* lignes */
        {1, 4, 7}, {2, 5, 8}, {3, 6, 9}, /* colonnes */
        {1, 5, 9}, {3, 5, 7},            /* diagonales */
    };

    for (size_t i = 0; i < 8; i++) {
        char a = p->cases[(LIGNES[i][0] - 1) / TAILLE][(LIGNES[i][0] - 1) % TAILLE];
        char b = p->cases[(LIGNES[i][1] - 1) / TAILLE][(LIGNES[i][1] - 1) % TAILLE];
        char c = p->cases[(LIGNES[i][2] - 1) / TAILLE][(LIGNES[i][2] - 1) % TAILLE];
        if (a != VIDE && a == b && b == c) {
            return a;
        }
    }
    return VIDE;
}

bool plateau_plein(const Plateau *p)
{
    for (int l = 0; l < TAILLE; l++) {
        for (int c = 0; c < TAILLE; c++) {
            if (p->cases[l][c] == VIDE) {
                return false;
            }
        }
    }
    return true;
}

/* Cherche un coup qui fait gagner `symbole`. Retourne 0 s'il n'y en a pas. */
static int coup_gagnant(const Plateau *p, char symbole)
{
    for (int numero = 1; numero <= TAILLE * TAILLE; numero++) {
        Plateau essai = *p; /* copie du plateau : on teste sans modifier l'original */
        if (plateau_jouer(&essai, numero, symbole) && plateau_gagnant(&essai) == symbole) {
            return numero;
        }
    }
    return 0;
}

static bool case_libre(const Plateau *p, int numero)
{
    return p->cases[(numero - 1) / TAILLE][(numero - 1) % TAILLE] == VIDE;
}

int ia_choisir_coup(const Plateau *p, char symbole_ia)
{
    char adversaire = (symbole_ia == 'X') ? 'O' : 'X';

    int coup = coup_gagnant(p, symbole_ia);
    if (coup != 0) {
        return coup;
    }
    coup = coup_gagnant(p, adversaire);
    if (coup != 0) {
        return coup;
    }

    static const int PREFERENCES[] = {5, 1, 3, 7, 9, 2, 4, 6, 8};
    for (size_t i = 0; i < sizeof PREFERENCES / sizeof PREFERENCES[0]; i++) {
        if (case_libre(p, PREFERENCES[i])) {
            return PREFERENCES[i];
        }
    }
    return 0; /* plateau plein */
}
