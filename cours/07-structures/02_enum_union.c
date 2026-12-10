/*
 * LEÇON 7.2 — enum (liste de constantes nommées) et union
 */
#include <stdio.h>

/* enum : donner des NOMS à des valeurs au lieu de "nombres magiques" */
typedef enum {
    ROUGE,  /* 0 */
    ORANGE, /* 1 */
    VERT,   /* 2 */
} Feu;

typedef enum {
    LUNDI = 1, /* on peut choisir la valeur de départ */
    MARDI,
    MERCREDI,
} Jour;

static const char *feu_vers_texte(Feu feu)
{
    switch (feu) { /* -Wall prévient si on oublie un cas de l'enum ! */
    case ROUGE:
        return "Stop";
    case ORANGE:
        return "Ralentir";
    case VERT:
        return "Passer";
    }
    return "?";
}

/* union : plusieurs champs qui PARTAGENT la même mémoire.
   On l'utilise presque toujours avec un "tag" qui dit quel champ est valide. */
typedef enum { FORME_CERCLE, FORME_RECTANGLE } TypeForme;

typedef struct {
    TypeForme type; /* le "tag" */
    union {
        struct {
            double rayon;
        } cercle;
        struct {
            double largeur, hauteur;
        } rectangle;
    } donnees;
} Forme;

static double aire(const Forme *f)
{
    switch (f->type) {
    case FORME_CERCLE:
        return 3.14159265 * f->donnees.cercle.rayon * f->donnees.cercle.rayon;
    case FORME_RECTANGLE:
        return f->donnees.rectangle.largeur * f->donnees.rectangle.hauteur;
    }
    return 0.0;
}

int main(void)
{
    for (Feu f = ROUGE; f <= VERT; f++) {
        printf("Feu %d : %s\n", (int)f, feu_vers_texte(f));
    }
    printf("MERCREDI = %d\n", (int)MERCREDI);

    Forme formes[] = {
        {.type = FORME_CERCLE, .donnees.cercle = {.rayon = 2.0}},
        {.type = FORME_RECTANGLE, .donnees.rectangle = {.largeur = 3.0, .hauteur = 4.0}},
    };
    for (size_t i = 0; i < 2; i++) {
        printf("Aire de la forme %zu : %.2f\n", i, aire(&formes[i]));
    }
    printf("sizeof(Forme) = %zu octets\n", sizeof(Forme));
    return 0;
}
