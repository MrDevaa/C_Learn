/*
 * saisie.c — Implémentation de la lecture sécurisée du clavier.
 */
#include "saisie.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool saisie_ligne(const char *invite, char *buffer, size_t taille)
{
    if (buffer == NULL || taille == 0) {
        return false;
    }
    if (invite != NULL) {
        printf("%s", invite);
        fflush(stdout); /* affiche l'invite même sans '\n' */
    }

    int taille_int = taille > INT_MAX ? INT_MAX : (int)taille;
    if (fgets(buffer, taille_int, stdin) == NULL) {
        buffer[0] = '\0';
        return false; /* fin de l'entrée ou erreur */
    }

    size_t longueur = strcspn(buffer, "\r\n");
    bool ligne_complete = buffer[longueur] != '\0';
    buffer[longueur] = '\0';

    if (!ligne_complete) {
        /* Ligne trop longue : on jette le reste pour ne pas polluer la suite. */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
    return true;
}

bool convertir_entier(const char *texte, long *resultat)
{
    char *fin = NULL;
    errno = 0;
    long valeur = strtol(texte, &fin, 10);

    if (fin == texte || errno == ERANGE) {
        return false; /* aucun chiffre lu, ou nombre trop grand */
    }
    while (isspace((unsigned char)*fin)) {
        fin++; /* on tolère les espaces après le nombre */
    }
    if (*fin != '\0') {
        return false; /* il reste des caractères : "12abc" est refusé */
    }
    *resultat = valeur;
    return true;
}

bool saisie_entier(const char *invite, int min, int max, int *resultat)
{
    char ligne[128];

    for (;;) {
        if (!saisie_ligne(invite, ligne, sizeof ligne)) {
            return false;
        }
        long valeur;
        if (!convertir_entier(ligne, &valeur)) {
            printf("Saisie invalide : tapez un nombre entier.\n");
            continue;
        }
        if (valeur < min || valeur > max) {
            printf("Le nombre doit etre compris entre %d et %d.\n", min, max);
            continue;
        }
        *resultat = (int)valeur;
        return true;
    }
}

bool saisie_double(const char *invite, double *resultat)
{
    char ligne[128];

    for (;;) {
        if (!saisie_ligne(invite, ligne, sizeof ligne)) {
            return false;
        }
        char *fin = NULL;
        errno = 0;
        double valeur = strtod(ligne, &fin);
        while (isspace((unsigned char)*fin)) {
            fin++;
        }
        if (fin == ligne || *fin != '\0' || errno == ERANGE) {
            printf("Saisie invalide : tapez un nombre (ex : 3.14).\n");
            continue;
        }
        *resultat = valeur;
        return true;
    }
}

bool saisie_oui_non(const char *invite, bool *reponse)
{
    char ligne[16];

    for (;;) {
        if (!saisie_ligne(invite, ligne, sizeof ligne)) {
            return false;
        }
        char c = (char)tolower((unsigned char)ligne[0]);
        if (c == 'o' || c == 'y') {
            *reponse = true;
            return true;
        }
        if (c == 'n') {
            *reponse = false;
            return true;
        }
        printf("Repondez par o (oui) ou n (non).\n");
    }
}
