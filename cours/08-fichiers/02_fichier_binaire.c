/*
 * LEÇON 8.2 — Fichier binaire : sauvegarder des structures avec fwrite / fread
 *
 * Avantage : rapide et simple. Inconvénient : le fichier n'est pas lisible par
 * un humain et dépend de la machine (taille des types, ordre des octets).
 * Pour échanger des données entre machines, préférez un format texte (CSV, JSON).
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char nom[32];
    int niveau;
    double experience;
} Personnage;

#define FICHIER "sauvegarde.dat"

int main(void)
{
    Personnage equipe[3] = {
        {"Guerrier", 12, 1530.5},
        {"Mage", 15, 2210.0},
        {"Archer", 9, 870.25},
    };

    /* --- Écriture --- */
    FILE *f = fopen(FICHIER, "wb");
    if (f == NULL) {
        perror(FICHIER);
        return EXIT_FAILURE;
    }
    size_t ecrits = fwrite(equipe, sizeof equipe[0], 3, f);
    fclose(f);
    printf("%zu personnages sauvegardes.\n", ecrits);

    /* --- Lecture --- */
    Personnage charges[3];
    f = fopen(FICHIER, "rb");
    if (f == NULL) {
        perror(FICHIER);
        return EXIT_FAILURE;
    }
    size_t lus = fread(charges, sizeof charges[0], 3, f);
    fclose(f);

    for (size_t i = 0; i < lus; i++) {
        printf("%-10s niveau %2d  xp %.2f\n", charges[i].nom, charges[i].niveau,
               charges[i].experience);
    }

    remove(FICHIER);
    return EXIT_SUCCESS;
}
