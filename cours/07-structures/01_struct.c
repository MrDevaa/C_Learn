/*
 * LEÇON 7.1 — Les structures : regrouper des données qui vont ensemble
 */
#include <math.h>
#include <stdio.h>

/* typedef permet d'écrire "Point" au lieu de "struct Point" */
typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    char nom[32];
    int age;
    double moyenne;
} Eleve;

static double distance(Point a, Point b) /* passage par valeur : copie */
{
    double dx = b.x - a.x;
    double dy = b.y - a.y;
    return sqrt(dx * dx + dy * dy);
}

/* Pour une grosse structure ou pour la modifier : passer un POINTEUR */
static void deplacer(Point *p, double dx, double dy)
{
    p->x += dx; /* p->x est un raccourci pour (*p).x */
    p->y += dy;
}

static void afficher_eleve(const Eleve *e)
{
    printf("%-10s %3d ans  moyenne %.1f\n", e->nom, e->age, e->moyenne);
}

int main(void)
{
    Point a = {0.0, 0.0};
    Point b = {.x = 3.0, .y = 4.0}; /* initialisation désignée (C99) : très lisible */

    printf("Distance a-b = %.1f\n", distance(a, b));

    deplacer(&a, 1.0, 1.0);
    printf("a deplace en (%.1f, %.1f)\n", a.x, a.y);

    /* Tableau de structures */
    Eleve classe[] = {
        {"Alice", 15, 14.5},
        {"Bob", 16, 11.0},
        {"Chloe", 15, 17.25},
    };
    size_t nb = sizeof classe / sizeof classe[0];

    const Eleve *meilleur = &classe[0];
    for (size_t i = 0; i < nb; i++) {
        afficher_eleve(&classe[i]);
        if (classe[i].moyenne > meilleur->moyenne) {
            meilleur = &classe[i];
        }
    }
    printf("Meilleure moyenne : %s\n", meilleur->nom);

    /* Copier une structure : = copie tous les champs (même les tableaux dedans) */
    Eleve copie = classe[1];
    copie.age = 99;
    printf("Original %d ans, copie %d ans\n", classe[1].age, copie.age);
    return 0;
}
