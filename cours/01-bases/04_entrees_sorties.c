/*
 * LEÇON 1.4 — Lire le clavier (correctement !)
 *
 * scanf() est souvent enseigné en premier, mais il a de gros pièges.
 * La méthode recommandée : fgets() pour lire une ligne, puis la convertir.
 */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    char ligne[100]; /* tampon pour recevoir le texte tapé */

    /* ---------- 1) Lire du texte ---------- */
    printf("Comment t'appelles-tu ? ");
    if (fgets(ligne, sizeof ligne, stdin) == NULL) {
        return 1; /* fin de l'entrée (Ctrl+D sous Linux, Ctrl+Z puis Entree sous Windows) */
    }
    ligne[strcspn(ligne, "\n")] = '\0'; /* fgets garde le '\n' : on l'enlève */
    printf("Bonjour %s !\n", ligne);

    /* ---------- 2) Lire un nombre entier ---------- */
    printf("Quel age as-tu ? ");
    if (fgets(ligne, sizeof ligne, stdin) == NULL) {
        return 1;
    }
    char *fin;
    errno = 0;
    long age = strtol(ligne, &fin, 10); /* 10 = base décimale */

    if (fin == ligne || errno == ERANGE) {
        printf("Ce n'est pas un nombre valide.\n");
    } else {
        printf("Dans 10 ans tu auras %ld ans.\n", age + 10);
    }

    /* ---------- 3) Pourquoi pas scanf ? ----------
     *   int n;
     *   scanf("%d", &n);
     * - si on tape "abc" : scanf renvoie 0, n n'est pas rempli, et "abc" reste
     *   dans le tampon -> dans une boucle, c'est une boucle infinie ;
     * - le '\n' reste dans le tampon et perturbe la lecture suivante ;
     * - scanf("%s", tab) peut déborder du tableau (faille de sécurité).
     * Si vous utilisez quand même scanf : TOUJOURS vérifier sa valeur de retour
     *   if (scanf("%d", &n) != 1) { ...erreur... }
     * et limiter la taille des chaînes : scanf("%99s", tab).
     */

    /* Voir projets/commun/saisie.c pour une version réutilisable et complète. */
    return 0;
}
