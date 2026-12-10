/*
 * aleatoire.h — Petits outils pour les nombres aléatoires des jeux.
 *
 * rand() suffit largement pour des jeux. Pour de la sécurité (mots de passe,
 * cryptographie), il ne faut JAMAIS utiliser rand() : il faut une source
 * cryptographique fournie par le système (getrandom, BCryptGenRandom...).
 */
#ifndef ALEATOIRE_H
#define ALEATOIRE_H

/* À appeler UNE SEULE FOIS au début du programme (dans main). */
void aleatoire_initialiser(void);

/* Retourne un entier aléatoire entre min et max INCLUS. */
int aleatoire_entre(int min, int max);

#endif /* ALEATOIRE_H */
