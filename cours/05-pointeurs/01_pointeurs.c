/*
 * LEÇON 5.1 — Les pointeurs (LA notion clé du C)
 *
 * Toute variable est rangée en mémoire à une ADRESSE.
 * Un pointeur est une variable qui contient une adresse.
 *
 *   int  x = 42;   -> une case qui contient 42
 *   int *p = &x;   -> p contient l'adresse de x ("p pointe sur x")
 *   *p             -> la valeur à l'adresse contenue dans p (= 42)
 *
 *   &  = "adresse de"      *  = "valeur pointée par"
 */
#include <stdio.h>

/* Grâce aux pointeurs, une fonction peut MODIFIER les variables de l'appelant. */
static void echanger(int *a, int *b)
{
    int temporaire = *a;
    *a = *b;
    *b = temporaire;
}

/* Les pointeurs permettent aussi de "renvoyer" plusieurs résultats. */
static void division(int dividende, int diviseur, int *quotient, int *reste)
{
    *quotient = dividende / diviseur;
    *reste = dividende % diviseur;
}

int main(void)
{
    int x = 42;
    int *p = &x;

    printf("x         = %d\n", x);
    printf("&x        = %p  (adresse de x)\n", (void *)&x);
    printf("p         = %p  (p contient la meme adresse)\n", (void *)p);
    printf("*p        = %d  (valeur pointee)\n", *p);

    *p = 100; /* modifie x à travers le pointeur */
    printf("apres *p = 100, x vaut %d\n", x);

    /* --- Échange de deux variables --- */
    int a = 1, b = 2;
    echanger(&a, &b);
    printf("\napres echanger : a = %d, b = %d\n", a, b);

    /* --- Plusieurs valeurs de retour --- */
    int q, r;
    division(17, 5, &q, &r);
    printf("17 / 5 = %d reste %d\n", q, r);

    /* --- NULL : un pointeur qui ne pointe sur rien --- */
    int *rien = NULL;
    if (rien == NULL) {
        printf("\nrien est NULL : on ne doit PAS faire *rien (plantage)\n");
    }

    /* --- const et pointeurs --- */
    const int *lecture_seule = &x; /* on ne peut pas modifier x via ce pointeur */
    printf("lecture seule : %d\n", *lecture_seule);
    /* *lecture_seule = 5;  <- erreur de compilation, c'est voulu ! */

    return 0;
}

/*
 * RÈGLES D'OR
 * 1. Toujours initialiser un pointeur (à une adresse valide ou à NULL).
 * 2. Vérifier qu'un pointeur n'est pas NULL avant de le déréférencer (*p).
 * 3. Ne jamais renvoyer l'adresse d'une variable locale : elle est détruite
 *    à la fin de la fonction (pointeur "pendant" / dangling pointer).
 * 4. Utiliser const quand on ne veut que lire.
 */
