/*
 * geometrie.h — L'INTERFACE du module : ce que les autres fichiers ont le droit
 * d'utiliser. On n'y met que des déclarations (types, prototypes, constantes).
 */
#ifndef GEOMETRIE_H /* "include guard" : évite les doubles inclusions */
#define GEOMETRIE_H

typedef struct {
    double largeur;
    double hauteur;
} Rectangle;

double rectangle_aire(Rectangle r);
double rectangle_perimetre(Rectangle r);
double cercle_aire(double rayon);

#endif /* GEOMETRIE_H */
