/*
 * LEÇON 1.3 — Les opérateurs
 */
#include <stdio.h>

int main(void)
{
    int a = 17, b = 5;

    /* --- Arithmétiques --- */
    printf("a + b = %d\n", a + b);
    printf("a - b = %d\n", a - b);
    printf("a * b = %d\n", a * b);
    printf("a / b = %d   <- division ENTIERE (la partie decimale est perdue)\n", a / b);
    printf("a %% b = %d   <- modulo : le reste de la division\n", a % b);
    printf("a / (double)b = %.2f <- division reelle grace au cast\n", a / (double)b);

    /* --- Affectation composée --- */
    int x = 10;
    x += 5; /* x = x + 5  -> 15 */
    x -= 3; /* x = x - 3  -> 12 */
    x *= 2; /* x = x * 2  -> 24 */
    x /= 4; /* x = x / 4  -> 6  */
    x %= 4; /* x = x % 4  -> 2  */
    printf("\nx = %d\n", x);

    /* --- Incrémentation --- */
    int i = 0;
    i++; /* i vaut 1 */
    ++i; /* i vaut 2 */
    printf("i = %d\n", i);
    /* Bonne pratique : n'utilisez pas i++ au milieu d'une expression compliquée
       (ex : t[i] = i++;) -> comportement indéfini ! Une instruction = une action. */

    /* --- Comparaisons : le résultat vaut 1 (vrai) ou 0 (faux) --- */
    printf("\na == b : %d\n", a == b);
    printf("a != b : %d\n", a != b);
    printf("a >  b : %d\n", a > b);
    printf("a <= b : %d\n", a <= b);

    /* --- Logiques --- */
    int age = 20;
    int a_permis = 1;
    printf("\nPeut conduire : %d\n", age >= 18 && a_permis);   /* ET */
    printf("Tarif reduit  : %d\n", age < 18 || age > 65);     /* OU */
    printf("Pas de permis : %d\n", !a_permis);                /* NON */

    /* --- Priorité : dans le doute, mettez des parenthèses ! --- */
    printf("\n2 + 3 * 4   = %d\n", 2 + 3 * 4);
    printf("(2 + 3) * 4 = %d\n", (2 + 3) * 4);

    /* --- Piège classique : = (affectation) n'est pas == (comparaison) ---
       if (x = 5)  -> affecte 5 à x et c'est toujours vrai ! -Wall vous prévient. */

    return 0;
}
