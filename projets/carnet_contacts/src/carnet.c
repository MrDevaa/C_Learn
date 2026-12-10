#include "carnet.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void carnet_initialiser(Carnet *carnet)
{
    carnet->contacts = NULL;
    carnet->nombre = 0;
    carnet->capacite = 0;
}

void carnet_liberer(Carnet *carnet)
{
    free(carnet->contacts); /* free(NULL) est autorisé et ne fait rien */
    carnet_initialiser(carnet);
}

bool carnet_ajouter(Carnet *carnet, const Contact *contact)
{
    if (carnet->nombre == carnet->capacite) {
        /* Plein : on double la capacité (stratégie classique, efficace). */
        size_t nouvelle_capacite = carnet->capacite == 0 ? 4 : carnet->capacite * 2;

        /* Bonne pratique : realloc dans une variable TEMPORAIRE.
           Si realloc échoue, il renvoie NULL mais l'ancien bloc reste valide :
           écrire directement carnet->contacts = realloc(...) le perdrait (fuite). */
        Contact *nouveau = realloc(carnet->contacts, nouvelle_capacite * sizeof *nouveau);
        if (nouveau == NULL) {
            return false;
        }
        carnet->contacts = nouveau;
        carnet->capacite = nouvelle_capacite;
    }
    carnet->contacts[carnet->nombre] = *contact; /* copie de la structure */
    carnet->nombre++;
    return true;
}

bool carnet_supprimer(Carnet *carnet, size_t index)
{
    if (index >= carnet->nombre) {
        return false;
    }
    /* On décale tous les contacts suivants d'une case vers la gauche. */
    memmove(&carnet->contacts[index], &carnet->contacts[index + 1],
            (carnet->nombre - index - 1) * sizeof carnet->contacts[0]);
    carnet->nombre--;
    return true;
}

/* strstr insensible à la casse (n'existe pas en C standard). */
static bool contient_sans_casse(const char *texte, const char *motif)
{
    size_t n = strlen(motif);
    for (; *texte != '\0'; texte++) {
        size_t i = 0;
        while (i < n && texte[i] != '\0' &&
               tolower((unsigned char)texte[i]) == tolower((unsigned char)motif[i])) {
            i++;
        }
        if (i == n) {
            return true;
        }
    }
    return n == 0;
}

static void afficher_contact(size_t numero, const Contact *c)
{
    printf("%3zu. %-20s %-15s %s\n", numero, c->nom, c->telephone, c->email);
}

size_t carnet_rechercher(const Carnet *carnet, const char *texte)
{
    size_t trouves = 0;
    for (size_t i = 0; i < carnet->nombre; i++) {
        if (contient_sans_casse(carnet->contacts[i].nom, texte)) {
            afficher_contact(i + 1, &carnet->contacts[i]);
            trouves++;
        }
    }
    return trouves;
}

void carnet_afficher(const Carnet *carnet)
{
    if (carnet->nombre == 0) {
        printf("(carnet vide)\n");
        return;
    }
    printf("%4s %-20s %-15s %s\n", "N.", "Nom", "Telephone", "Email");
    for (size_t i = 0; i < carnet->nombre; i++) {
        afficher_contact(i + 1, &carnet->contacts[i]);
    }
}

bool carnet_sauvegarder(const Carnet *carnet, const char *chemin)
{
    FILE *f = fopen(chemin, "w");
    if (f == NULL) {
        perror(chemin); /* affiche la raison de l'erreur (droits, dossier...) */
        return false;
    }
    for (size_t i = 0; i < carnet->nombre; i++) {
        const Contact *c = &carnet->contacts[i];
        fprintf(f, "%s;%s;%s\n", c->nom, c->telephone, c->email);
    }
    /* fclose peut échouer (disque plein...) : on vérifie aussi. */
    return fclose(f) == 0;
}

/* Copie le champ jusqu'au prochain ';' (ou fin de chaîne). Retourne la suite. */
static const char *lire_champ(const char *source, char *destination, size_t taille)
{
    size_t longueur = strcspn(source, ";\r\n");
    if (longueur >= taille) {
        longueur = taille - 1; /* on tronque si c'est trop long */
    }
    memcpy(destination, source, longueur);
    destination[longueur] = '\0';

    source += strcspn(source, ";\r\n");
    return (*source == ';') ? source + 1 : source;
}

bool carnet_charger(Carnet *carnet, const char *chemin)
{
    FILE *f = fopen(chemin, "r");
    if (f == NULL) {
        return false; /* pas encore de fichier : ce n'est pas une erreur grave */
    }

    char ligne[NOM_MAX + TEL_MAX + EMAIL_MAX + 8];
    while (fgets(ligne, sizeof ligne, f) != NULL) {
        if (ligne[0] == '\n' || ligne[0] == '\0') {
            continue;
        }
        Contact c;
        const char *p = lire_champ(ligne, c.nom, sizeof c.nom);
        p = lire_champ(p, c.telephone, sizeof c.telephone);
        lire_champ(p, c.email, sizeof c.email);

        if (!carnet_ajouter(carnet, &c)) {
            fclose(f);
            return false;
        }
    }
    fclose(f);
    return true;
}
