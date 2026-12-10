/*
 * regles.h — Règles du pierre-feuille-ciseaux (logique pure, testable).
 */
#ifndef REGLES_H
#define REGLES_H

typedef enum { PIERRE, FEUILLE, CISEAUX, NB_COUPS } Coup;

typedef enum { EGALITE, VICTOIRE, DEFAITE } Issue;

/* Issue de la manche du point de vue du joueur. */
Issue comparer_coups(Coup joueur, Coup adversaire);

/* Nom lisible d'un coup ("Pierre"...). */
const char *nom_coup(Coup coup);

#endif /* REGLES_H */
