/*
 * jeu.h — Logique du jeu du nombre mystère.
 *
 * Bonne pratique : on SÉPARE la logique (ici) de l'affichage / du clavier
 * (main.c). Avantage : la logique peut être testée automatiquement
 * (voir tests/test_nombre_mystere.c).
 */
#ifndef JEU_H
#define JEU_H

/* Résultat de la comparaison entre une proposition et le nombre secret. */
typedef enum {
    TROP_PETIT,
    TROP_GRAND,
    TROUVE
} Comparaison;

/* Une difficulté = un intervalle et un nombre d'essais maximum. */
typedef struct {
    const char *nom;
    int min;
    int max;
    int essais_max;
} Difficulte;

/* Les difficultés disponibles (définies dans jeu.c). */
extern const Difficulte DIFFICULTES[];
extern const int NB_DIFFICULTES;

/* Compare la proposition au secret. Fonction "pure" : facile à tester. */
Comparaison jeu_comparer(int secret, int proposition);

/*
 * Joue une partie complète.
 * Retourne le nombre d'essais utilisés si le joueur gagne,
 * 0 s'il a perdu, -1 si l'entrée clavier a été fermée.
 */
int jeu_partie(const Difficulte *difficulte);

#endif /* JEU_H */
