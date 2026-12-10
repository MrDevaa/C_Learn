/*
 * LEÇON 1.1 — Le tout premier programme : "Hello, World!"
 *
 * Compiler :  gcc -std=c17 -Wall -Wextra 01_hello.c -o hello
 * Lancer   :  ./hello        (Windows : .\hello.exe)
 */

/* #include copie le contenu d'un "en-tête" (header) de la bibliothèque standard.
   <stdio.h> = Standard Input/Output : il fournit printf(). */
#include <stdio.h>
#include <stdlib.h> /* pour EXIT_SUCCESS */

/*
 * main() est le POINT D'ENTRÉE : c'est la première fonction exécutée.
 * - "int" : main renvoie un entier au système (0 = tout s'est bien passé).
 * - "(void)" : main ne prend aucun paramètre. En C, écrire () sans void
 *   voulait dire "paramètres inconnus" avant C23 : on écrit (void) par habitude.
 */
int main(void)
{
    // Un commentaire sur une ligne (depuis C99)
    printf("Hello, World!\n"); /* \n = retour à la ligne */
    printf("Bienvenue dans le cours de C.\n");

    return EXIT_SUCCESS; /* équivalent à return 0; */
}

/*
 * À RETENIR
 * - Chaque instruction se termine par un point-virgule ;
 * - Les blocs de code sont entre accolades { }
 * - Le C est sensible à la casse : main != Main
 *
 * EXERCICE : affiche ton prénom et ton âge sur deux lignes différentes.
 */
