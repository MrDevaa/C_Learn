/*
 * LEÇON 3.2 — Portée des variables, durée de vie, "static"
 */
#include <stdio.h>

/* Variable GLOBALE : visible partout dans ce fichier. À éviter autant que
   possible : n'importe quelle fonction peut la modifier -> bugs difficiles. */
static int compteur_global = 0;

static void compter_appels(void)
{
    /* Variable LOCALE "static" : initialisée une seule fois, elle GARDE sa
       valeur entre les appels (elle vit pendant tout le programme). */
    static int nb_appels = 0;
    nb_appels++;
    compteur_global++;
    printf("Appel numero %d\n", nb_appels);
}

static void portee(void)
{
    int x = 1; /* locale : détruite à la fin de la fonction */
    {
        int y = 2; /* nouvelle variable, visible uniquement dans ce bloc */
        printf("y dans le bloc interne : %d (x = %d)\n", y, x);
    }
    printf("x dans la fonction : %d\n", x);
}

int main(void)
{
    compter_appels();
    compter_appels();
    compter_appels();
    printf("compteur_global = %d\n", compteur_global);

    portee();

    for (int i = 0; i < 3; i++) {
        int carre = i * i; /* recréée à chaque tour */
        printf("i=%d carre=%d\n", i, carre);
    }
    /* printf("%d", i);  <- erreur : i n'existe plus ici */
    return 0;
}

/*
 * À RETENIR — les 3 sens de "static" en C :
 * 1. static devant une fonction ou une globale : visible SEULEMENT dans ce fichier.
 * 2. static devant une variable locale : elle conserve sa valeur entre les appels.
 * 3. (dans un paramètre tableau : int t[static 10] -> "au moins 10 éléments", rare)
 */
