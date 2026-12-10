/*
 * LEÇON 3.1 — Les fonctions
 *
 * Une fonction = un bloc de code nommé, réutilisable, qui fait UNE chose.
 *   type_retour nom(paramètres) { ... return valeur; }
 */
#include <stdbool.h>
#include <stdio.h>

/* --- PROTOTYPES (déclarations) : annoncent les fonctions avant main ---
   "static" = la fonction n'est visible que dans ce fichier (bonne pratique
   pour tout ce qui n'a pas besoin d'être utilisé ailleurs). */
static int carre(int x);
static double moyenne(double a, double b);
static bool est_premier(int n);
static void afficher_ligne(int longueur, char symbole);

int main(void)
{
    printf("carre(7) = %d\n", carre(7));
    printf("moyenne(12, 15) = %.1f\n", moyenne(12.0, 15.0));

    printf("Nombres premiers < 30 : ");
    for (int i = 0; i < 30; i++) {
        if (est_premier(i)) {
            printf("%d ", i);
        }
    }
    printf("\n");

    afficher_ligne(20, '=');

    /* PASSAGE PAR VALEUR : la fonction reçoit une COPIE.
       carre(n) ne peut pas modifier n. Pour modifier une variable de
       l'appelant il faut un pointeur (voir niveau 5). */
    int n = 4;
    int resultat = carre(n);
    printf("n vaut toujours %d, son carre est %d\n", n, resultat);
    return 0;
}

/* --- DÉFINITIONS --- */

static int carre(int x)
{
    return x * x;
}

static double moyenne(double a, double b)
{
    return (a + b) / 2.0;
}

static bool est_premier(int n)
{
    if (n < 2) {
        return false;
    }
    for (int d = 2; d * d <= n; d++) { /* inutile d'aller au-delà de la racine */
        if (n % d == 0) {
            return false; /* on peut sortir de la fonction dès qu'on sait */
        }
    }
    return true;
}

/* void = la fonction ne renvoie rien */
static void afficher_ligne(int longueur, char symbole)
{
    for (int i = 0; i < longueur; i++) {
        putchar(symbole);
    }
    putchar('\n');
}

/*
 * BONNES PRATIQUES
 * - Une fonction = une responsabilité, idéalement < 30-40 lignes.
 * - Un nom qui dit ce qu'elle fait : calculer_moyenne(), est_valide()...
 * - Pas de variables globales modifiables : passez ce dont la fonction a besoin
 *   en paramètre.
 */
