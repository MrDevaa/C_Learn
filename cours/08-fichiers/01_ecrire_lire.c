/*
 * LEÇON 8.1 — Écrire et lire un fichier texte
 */
#include <stdio.h>
#include <stdlib.h>

#define NOM_FICHIER "scores.txt"

static int ecrire_scores(void)
{
    /* Modes : "r" lire, "w" écrire (écrase), "a" ajouter à la fin,
               ajouter "b" pour un fichier binaire ("rb", "wb"). */
    FILE *f = fopen(NOM_FICHIER, "w");
    if (f == NULL) {
        perror("Impossible d'ouvrir " NOM_FICHIER); /* affiche la raison */
        return 0;
    }

    fprintf(f, "Alice 120\n");
    fprintf(f, "Bob 95\n");
    fprintf(f, "Chloe 150\n");

    if (fclose(f) != 0) { /* fclose écrit réellement les données : on vérifie */
        perror("fclose");
        return 0;
    }
    return 1;
}

static int lire_scores(void)
{
    FILE *f = fopen(NOM_FICHIER, "r");
    if (f == NULL) {
        perror("Impossible de lire " NOM_FICHIER);
        return 0;
    }

    char ligne[128];
    int total = 0;
    /* Lire ligne par ligne : fgets renvoie NULL à la fin du fichier */
    while (fgets(ligne, sizeof ligne, f) != NULL) {
        char nom[64];
        int score;
        /* sscanf analyse la ligne déjà lue (plus sûr que fscanf directement).
           %63s : on limite à 63 caractères + '\0' pour ne pas déborder de nom. */
        if (sscanf(ligne, "%63s %d", nom, &score) == 2) {
            printf("%-10s %4d\n", nom, score);
            total += score;
        }
    }
    printf("Total : %d\n", total);

    fclose(f);
    return 1;
}

static void ajouter_score(const char *nom, int score)
{
    FILE *f = fopen(NOM_FICHIER, "a"); /* "a" = append : ajout à la fin */
    if (f == NULL) {
        perror(NOM_FICHIER);
        return;
    }
    fprintf(f, "%s %d\n", nom, score);
    fclose(f);
}

int main(void)
{
    if (!ecrire_scores()) {
        return EXIT_FAILURE;
    }
    ajouter_score("David", 80);
    if (!lire_scores()) {
        return EXIT_FAILURE;
    }

    remove(NOM_FICHIER); /* nettoyage : supprime le fichier */
    return EXIT_SUCCESS;
}
