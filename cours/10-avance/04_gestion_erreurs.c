/*
 * LEÇON 10.4 — Gérer les erreurs proprement en C
 *
 * Le C n'a pas d'exceptions. Les conventions courantes :
 *  1. la fonction renvoie un code (0 / -1, bool, enum d'erreur) ;
 *  2. le vrai résultat passe par un pointeur ;
 *  3. errno + perror/strerror pour les erreurs système ;
 *  4. un seul point de sortie pour libérer les ressources ("goto nettoyage").
 */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    OK = 0,
    ERREUR_FICHIER,
    ERREUR_MEMOIRE,
    ERREUR_FORMAT,
} CodeErreur;

static const char *message_erreur(CodeErreur code)
{
    switch (code) {
    case OK:
        return "succes";
    case ERREUR_FICHIER:
        return "fichier introuvable";
    case ERREUR_MEMOIRE:
        return "memoire insuffisante";
    case ERREUR_FORMAT:
        return "format invalide";
    }
    return "erreur inconnue";
}

/* Exemple du pattern "goto nettoyage" : plusieurs ressources à libérer,
   un seul endroit pour le faire, quelle que soit l'erreur rencontrée. */
static CodeErreur compter_lignes(const char *chemin, size_t *resultat)
{
    CodeErreur code = OK;
    char *tampon = NULL;
    size_t lignes = 0; /* déclarée AVANT les goto (on ne saute pas une initialisation) */
    FILE *f = fopen(chemin, "r");

    if (f == NULL) {
        fprintf(stderr, "  fopen(\"%s\") : %s\n", chemin, strerror(errno));
        code = ERREUR_FICHIER;
        goto nettoyage;
    }

    tampon = malloc(256);
    if (tampon == NULL) {
        code = ERREUR_MEMOIRE;
        goto nettoyage;
    }

    while (fgets(tampon, 256, f) != NULL) {
        lignes++;
    }
    *resultat = lignes;

nettoyage:
    free(tampon); /* free(NULL) ne fait rien : pas besoin de tester */
    if (f != NULL) {
        fclose(f);
    }
    return code;
}

int main(int argc, char *argv[])
{
    /* Par défaut on compte les lignes de ce fichier source lui-même */
    const char *chemin = (argc > 1) ? argv[1] : "cours/10-avance/04_gestion_erreurs.c";

    size_t lignes = 0;
    CodeErreur code = compter_lignes(chemin, &lignes);
    if (code != OK) {
        fprintf(stderr, "Erreur : %s\n", message_erreur(code));
    } else {
        printf("%s contient %zu lignes.\n", chemin, lignes);
    }

    /* Un fichier qui n'existe pas -> erreur gérée proprement */
    code = compter_lignes("fichier_qui_n_existe_pas.txt", &lignes);
    printf("Resultat attendu : %s\n", message_erreur(code));

    return EXIT_SUCCESS;
}
