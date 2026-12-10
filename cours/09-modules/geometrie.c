/*
 * geometrie.c — L'IMPLÉMENTATION du module.
 */
#include "geometrie.h" /* on inclut SON propre header en premier : vérifie qu'il est autonome */

static const double PI = 3.14159265358979323846; /* privé à ce fichier */

double rectangle_aire(Rectangle r)
{
    return r.largeur * r.hauteur;
}

double rectangle_perimetre(Rectangle r)
{
    return 2.0 * (r.largeur + r.hauteur);
}

double cercle_aire(double rayon)
{
    return PI * rayon * rayon;
}
