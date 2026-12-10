/*
 * LEÇON 2.1 — Les conditions : if / else if / else et l'opérateur ternaire
 */
#include <stdio.h>

int main(void)
{
    int note = 14;

    /* Bonne pratique : TOUJOURS mettre des accolades, même pour une seule ligne.
       Ça évite des bugs célèbres (cf. la faille "goto fail" d'Apple en 2014). */
    if (note >= 16) {
        printf("Tres bien\n");
    } else if (note >= 14) {
        printf("Bien\n");
    } else if (note >= 10) {
        printf("Passable\n");
    } else {
        printf("Insuffisant\n");
    }

    /* Conditions combinées */
    int heure = 20;
    if (heure >= 8 && heure < 18) {
        printf("Le magasin est ouvert.\n");
    } else {
        printf("Le magasin est ferme.\n");
    }

    /* Opérateur ternaire :  condition ? valeur_si_vrai : valeur_si_faux
       Pratique pour une valeur simple, mais illisible si on l'imbrique. */
    int nombre = 7;
    const char *parite = (nombre % 2 == 0) ? "pair" : "impair";
    printf("%d est %s\n", nombre, parite);

    /* En C, toute valeur non nulle est "vraie", 0 est "faux". */
    int stock = 0;
    if (!stock) {
        printf("Rupture de stock !\n");
    }

    /* Piège : comparer des réels avec == (0.1 + 0.2 ne vaut pas exactement 0.3) */
    double somme = 0.1 + 0.2;
    if (somme == 0.3) {
        printf("egal\n");
    } else {
        printf("0.1 + 0.2 = %.17f (pas exactement 0.3 !)\n", somme);
    }
    return 0;
}
