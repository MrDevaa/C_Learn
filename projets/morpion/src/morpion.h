/*
 * morpion.h — Logique du morpion (tic-tac-toe), sans aucun affichage.
 */
#ifndef MORPION_H
#define MORPION_H

#include <stdbool.h>

#define TAILLE 3
#define VIDE ' '

typedef struct {
    char cases[TAILLE][TAILLE]; /* 'X', 'O' ou VIDE */
} Plateau;

/* Vide toutes les cases. */
void plateau_initialiser(Plateau *p);

/*
 * Place `symbole` dans la case numéro `numero` (1 à 9, comme un pavé numérique :
 * 1 2 3 / 4 5 6 / 7 8 9). Retourne false si la case est invalide ou occupée.
 */
bool plateau_jouer(Plateau *p, int numero, char symbole);

/* Retourne 'X' ou 'O' si un joueur a aligné 3 symboles, sinon VIDE. */
char plateau_gagnant(const Plateau *p);

/* Retourne true si toutes les cases sont occupées. */
bool plateau_plein(const Plateau *p);

/*
 * Choisit le coup de l'ordinateur (numéro de 1 à 9) :
 * 1) gagner si possible, 2) bloquer l'adversaire, 3) centre, 4) coin, 5) autre.
 */
int ia_choisir_coup(const Plateau *p, char symbole_ia);

#endif /* MORPION_H */
