/* Exercice 7 — Compter les lignes, mots et caractères d'un fichier (comme "wc").
   Usage : ex07_compter_mots <fichier>   (par défaut : README.md) */
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    const char *chemin = (argc > 1) ? argv[1] : "README.md";
    FILE *f = fopen(chemin, "r");
    if (f == NULL) {
        perror(chemin);
        return EXIT_FAILURE;
    }

    long lignes = 0, mots = 0, caracteres = 0;
    bool dans_un_mot = false;
    int c; /* int et pas char : pour pouvoir distinguer EOF */

    while ((c = fgetc(f)) != EOF) {
        caracteres++;
        if (c == '\n') {
            lignes++;
        }
        if (isspace(c)) {
            dans_un_mot = false;
        } else if (!dans_un_mot) {
            dans_un_mot = true;
            mots++;
        }
    }
    fclose(f);

    printf("%s : %ld lignes, %ld mots, %ld caracteres\n", chemin, lignes, mots, caracteres);
    return EXIT_SUCCESS;
}
