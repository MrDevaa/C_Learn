#include "calcul.h"

#include <ctype.h>
#include <math.h>
#include <stdlib.h>

CalculStatut calculer(double a, char op, double b, double *resultat)
{
    switch (op) {
    case '+':
        *resultat = a + b;
        return CALCUL_OK;
    case '-':
        *resultat = a - b;
        return CALCUL_OK;
    case '*':
    case 'x':
        *resultat = a * b;
        return CALCUL_OK;
    case '/':
        if (b == 0.0) {
            return CALCUL_DIVISION_PAR_ZERO;
        }
        *resultat = a / b;
        return CALCUL_OK;
    case '%':
        if (b == 0.0) {
            return CALCUL_DIVISION_PAR_ZERO;
        }
        *resultat = fmod(a, b); /* modulo pour les nombres réels */
        return CALCUL_OK;
    case '^':
        *resultat = pow(a, b);
        return CALCUL_OK;
    default:
        return CALCUL_OPERATEUR_INCONNU;
    }
}

CalculStatut racine_carree(double a, double *resultat)
{
    if (a < 0.0) {
        return CALCUL_RACINE_NEGATIVE;
    }
    *resultat = sqrt(a);
    return CALCUL_OK;
}

static const char *sauter_espaces(const char *s)
{
    while (isspace((unsigned char)*s)) {
        s++;
    }
    return s;
}

CalculStatut evaluer_expression(const char *expression, double *resultat)
{
    char *fin = NULL;

    /* 1) premier nombre */
    const char *p = sauter_espaces(expression);
    double a = strtod(p, &fin);
    if (fin == p) {
        return CALCUL_ERREUR_SYNTAXE;
    }

    /* 2) opérateur */
    p = sauter_espaces(fin);
    char op = *p;
    if (op == '\0') {
        return CALCUL_ERREUR_SYNTAXE;
    }
    p++;

    /* 3) second nombre */
    p = sauter_espaces(p);
    double b = strtod(p, &fin);
    if (fin == p) {
        return CALCUL_ERREUR_SYNTAXE;
    }

    /* 4) rien d'autre après */
    if (*sauter_espaces(fin) != '\0') {
        return CALCUL_ERREUR_SYNTAXE;
    }

    return calculer(a, op, b, resultat);
}

const char *calcul_message(CalculStatut statut)
{
    switch (statut) {
    case CALCUL_OK:
        return "OK";
    case CALCUL_DIVISION_PAR_ZERO:
        return "Erreur : division par zero";
    case CALCUL_OPERATEUR_INCONNU:
        return "Erreur : operateur inconnu (utilisez + - * / % ^)";
    case CALCUL_RACINE_NEGATIVE:
        return "Erreur : racine d'un nombre negatif";
    case CALCUL_ERREUR_SYNTAXE:
        return "Erreur : ecrivez par exemple 12 + 3.5";
    }
    return "Erreur inconnue";
}
