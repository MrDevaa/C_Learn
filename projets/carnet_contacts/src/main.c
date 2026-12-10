/*
 * Carnet de contacts — menu principal.
 * Les contacts sont enregistrés dans le fichier "contacts.csv" du dossier courant.
 */
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "carnet.h"
#include "saisie.h"

#define FICHIER "contacts.csv"

/* Lit un champ non vide, sans ';' (réservé au format du fichier). */
static bool saisir_champ(const char *invite, char *buffer, size_t taille)
{
    for (;;) {
        if (!saisie_ligne(invite, buffer, taille)) {
            return false;
        }
        if (buffer[0] == '\0') {
            printf("Ce champ ne peut pas etre vide.\n");
        } else if (strchr(buffer, ';') != NULL) {
            printf("Le caractere ';' est interdit.\n");
        } else {
            return true;
        }
    }
}

static bool menu_ajouter(Carnet *carnet)
{
    Contact c;
    if (!saisir_champ("Nom       : ", c.nom, sizeof c.nom) ||
        !saisir_champ("Telephone : ", c.telephone, sizeof c.telephone) ||
        !saisir_champ("Email     : ", c.email, sizeof c.email)) {
        return false;
    }
    if (carnet_ajouter(carnet, &c)) {
        printf("Contact ajoute.\n");
    } else {
        printf("Erreur : memoire insuffisante.\n");
    }
    return true;
}

int main(void)
{
    Carnet carnet;
    carnet_initialiser(&carnet);

    if (carnet_charger(&carnet, FICHIER)) {
        printf("%zu contact(s) charge(s) depuis %s.\n", carnet.nombre, FICHIER);
    }

    bool continuer = true;
    while (continuer) {
        printf("\n=== CARNET DE CONTACTS ===\n");
        printf("1. Afficher   2. Ajouter   3. Rechercher   4. Supprimer\n");
        printf("5. Sauvegarder   0. Sauvegarder et quitter\n");

        int choix;
        if (!saisie_entier("Ton choix : ", 0, 5, &choix)) {
            break;
        }

        switch (choix) {
        case 1:
            carnet_afficher(&carnet);
            break;
        case 2:
            continuer = menu_ajouter(&carnet);
            break;
        case 3: {
            char texte[NOM_MAX];
            if (!saisie_ligne("Nom a chercher : ", texte, sizeof texte)) {
                continuer = false;
                break;
            }
            if (carnet_rechercher(&carnet, texte) == 0) {
                printf("Aucun resultat.\n");
            }
            break;
        }
        case 4: {
            if (carnet.nombre == 0) {
                printf("Le carnet est vide.\n");
                break;
            }
            carnet_afficher(&carnet);
            int numero;
            if (!saisie_entier("Numero a supprimer : ", 1, (int)carnet.nombre, &numero)) {
                continuer = false;
                break;
            }
            carnet_supprimer(&carnet, (size_t)numero - 1);
            printf("Contact supprime.\n");
            break;
        }
        case 5:
            if (carnet_sauvegarder(&carnet, FICHIER)) {
                printf("Sauvegarde dans %s.\n", FICHIER);
            }
            break;
        case 0:
            continuer = false;
            break;
        default:
            break;
        }
    }

    if (carnet_sauvegarder(&carnet, FICHIER)) {
        printf("Carnet sauvegarde. A bientot !\n");
    }
    carnet_liberer(&carnet); /* chaque malloc/realloc doit avoir son free */
    return EXIT_SUCCESS;
}
