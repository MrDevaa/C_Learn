# ✊✋✌️ Pierre - Feuille - Ciseaux

Affronte l'ordinateur en plusieurs manches gagnantes.

## Notions de C utilisées
| Notion | Où ? |
|---|---|
| `enum` avec compteur final (`NB_COUPS`) | `Coup` |
| Arithmétique modulaire `%` pour un cycle | `comparer_coups()` |
| Conversion explicite (*cast*) `(Coup)` | `main.c` |
| Tableau `static const` local | `nom_coup()` |
| Logique séparée et testée | `tests/test_pierre_feuille_ciseaux.c` |

## Compiler et lancer
```bash
make run-pierre_feuille_ciseaux
```

## Pour aller plus loin
- Ajouter Lézard et Spock (5 coups) : la formule modulaire se généralise !
- Une IA qui retient les coups préférés du joueur.
