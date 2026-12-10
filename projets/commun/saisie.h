/*
 * saisie.h — Lecture SÉCURISÉE du clavier, partagée par tous les projets.
 *
 * Pourquoi ne pas utiliser scanf("%d", &x) directement ?
 *   - si l'utilisateur tape "abc", scanf échoue, laisse "abc" dans le tampon
 *     et le programme part en boucle infinie ;
 *   - scanf("%s") ne vérifie pas la taille -> dépassement de tampon.
 *
 * La bonne pratique : lire une LIGNE entière avec fgets(), puis la convertir
 * avec strtol()/strtod() en vérifiant les erreurs. C'est ce que fait ce module.
 */
#ifndef SAISIE_H
#define SAISIE_H

#include <stdbool.h>
#include <stddef.h>

/*
 * Affiche `invite` (peut être NULL) puis lit une ligne dans `buffer`.
 * Le '\n' final est retiré. Si la ligne est trop longue, le reste est ignoré.
 * Retourne false si l'entrée est terminée (EOF, Ctrl+D / Ctrl+Z).
 */
bool saisie_ligne(const char *invite, char *buffer, size_t taille);

/*
 * Redemande tant que l'utilisateur ne tape pas un entier entre min et max.
 * Retourne false uniquement en cas de EOF.
 */
bool saisie_entier(const char *invite, int min, int max, int *resultat);

/* Convertit un texte en entier. Retourne false si le texte n'est pas un entier valide. */
bool convertir_entier(const char *texte, long *resultat);

/* Redemande tant que l'utilisateur ne tape pas un nombre réel. */
bool saisie_double(const char *invite, double *resultat);

/* Pose une question oui/non (o/n). */
bool saisie_oui_non(const char *invite, bool *reponse);

#endif /* SAISIE_H */
