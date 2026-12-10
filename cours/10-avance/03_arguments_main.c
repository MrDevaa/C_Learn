/*
 * LEÇON 10.3 — Les arguments de la ligne de commande : argc / argv
 *
 * Exemple :  ./03_arguments_main bonjour 42 --majuscules
 *   argc = 4
 *   argv[0] = "./03_arguments_main"  (le nom du programme)
 *   argv[1] = "bonjour"
 *   argv[2] = "42"
 *   argv[3] = "--majuscules"
 */
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void afficher_usage(const char *programme)
{
    fprintf(stderr, "Usage : %s <mot> <repetitions> [--majuscules]\n", programme);
}

int main(int argc, char *argv[])
{
    printf("argc = %d\n", argc);
    for (int i = 0; i < argc; i++) {
        printf("argv[%d] = \"%s\"\n", i, argv[i]);
    }

    if (argc < 3) {
        afficher_usage(argv[0]);
        return EXIT_FAILURE; /* code de retour != 0 : signale une erreur au système */
    }

    const char *mot = argv[1];
    char *fin;
    long repetitions = strtol(argv[2], &fin, 10);
    if (*fin != '\0' || repetitions < 1 || repetitions > 100) {
        fprintf(stderr, "Erreur : <repetitions> doit etre un nombre entre 1 et 100\n");
        return EXIT_FAILURE;
    }

    bool majuscules = argc > 3 && strcmp(argv[3], "--majuscules") == 0;

    for (long i = 0; i < repetitions; i++) {
        for (const char *p = mot; *p != '\0'; p++) {
            putchar(majuscules ? toupper((unsigned char)*p) : *p);
        }
        putchar(' ');
    }
    putchar('\n');
    return EXIT_SUCCESS;
}

/*
 * Afficher le code de retour du dernier programme :
 *   Linux/macOS/Git Bash : echo $?
 *   PowerShell           : echo $LASTEXITCODE
 * Les messages d'erreur vont sur stderr (fprintf(stderr, ...)), les résultats sur stdout.
 */
