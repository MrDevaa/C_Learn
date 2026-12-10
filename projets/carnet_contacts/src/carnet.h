/*
 * carnet.h — Un carnet de contacts en mémoire dynamique, sauvegardé dans un fichier.
 *
 * C'est le projet "de synthèse" : structures, pointeurs, malloc/realloc/free,
 * chaînes de caractères et fichiers.
 */
#ifndef CARNET_H
#define CARNET_H

#include <stdbool.h>
#include <stddef.h>

#define NOM_MAX 64
#define TEL_MAX 24
#define EMAIL_MAX 96

typedef struct {
    char nom[NOM_MAX];
    char telephone[TEL_MAX];
    char email[EMAIL_MAX];
} Contact;

/* Tableau dynamique : il s'agrandit tout seul quand il est plein. */
typedef struct {
    Contact *contacts; /* bloc alloué avec malloc/realloc */
    size_t nombre;     /* nombre de contacts utilisés */
    size_t capacite;   /* nombre de places allouées */
} Carnet;

void carnet_initialiser(Carnet *carnet);

/* Libère la mémoire. À appeler OBLIGATOIREMENT avant la fin du programme. */
void carnet_liberer(Carnet *carnet);

/* Ajoute une copie du contact. Retourne false si la mémoire manque. */
bool carnet_ajouter(Carnet *carnet, const Contact *contact);

/* Supprime le contact à la position `index`. */
bool carnet_supprimer(Carnet *carnet, size_t index);

/* Affiche les contacts dont le nom contient `texte` (insensible à la casse). */
size_t carnet_rechercher(const Carnet *carnet, const char *texte);

void carnet_afficher(const Carnet *carnet);

/* Sauvegarde / chargement au format texte "nom;telephone;email" (une ligne par contact). */
bool carnet_sauvegarder(const Carnet *carnet, const char *chemin);
bool carnet_charger(Carnet *carnet, const char *chemin);

#endif /* CARNET_H */
