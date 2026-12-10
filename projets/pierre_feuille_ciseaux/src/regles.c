#include "regles.h"

Issue comparer_coups(Coup joueur, Coup adversaire)
{
    if (joueur == adversaire) {
        return EGALITE;
    }
    /* Astuce : chaque coup bat le coup "précédent" dans le cycle
       PIERRE(0) -> CISEAUX(2), FEUILLE(1) -> PIERRE(0), CISEAUX(2) -> FEUILLE(1). */
    if (((int)joueur + NB_COUPS - 1) % NB_COUPS == (int)adversaire) {
        return VICTOIRE;
    }
    return DEFAITE;
}

const char *nom_coup(Coup coup)
{
    static const char *const NOMS[NB_COUPS] = {"Pierre", "Feuille", "Ciseaux"};
    if ((int)coup < 0 || (int)coup >= NB_COUPS) {
        return "?";
    }
    return NOMS[coup];
}
