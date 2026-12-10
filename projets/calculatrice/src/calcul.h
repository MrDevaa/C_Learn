/*
 * calcul.h — Le "moteur" de la calculatrice, sans affichage (donc testable).
 */
#ifndef CALCUL_H
#define CALCUL_H

typedef enum {
    CALCUL_OK,
    CALCUL_DIVISION_PAR_ZERO,
    CALCUL_OPERATEUR_INCONNU,
    CALCUL_RACINE_NEGATIVE,
    CALCUL_ERREUR_SYNTAXE
} CalculStatut;

/* Effectue `a op b`. Opérateurs : + - * / % ^ (puissance). */
CalculStatut calculer(double a, char op, double b, double *resultat);

/* Racine carrée avec vérification. */
CalculStatut racine_carree(double a, double *resultat);

/*
 * Analyse une expression texte de la forme "nombre opérateur nombre"
 * (ex : "12.5 * 4", "7/2", "2 ^ 10") puis la calcule.
 */
CalculStatut evaluer_expression(const char *expression, double *resultat);

/* Message lisible pour un statut. */
const char *calcul_message(CalculStatut statut);

#endif /* CALCUL_H */
