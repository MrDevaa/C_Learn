# ❌⭕ Morpion (Tic-Tac-Toe)

Aligne 3 symboles (ligne, colonne ou diagonale) avant ton adversaire.
Les cases sont numérotées de 1 à 9 :

```
  1 | 2 | 3
 ---+---+---
  4 | 5 | 6
 ---+---+---
  7 | 8 | 9
```

## Fonctionnalités
- Mode 2 joueurs ou contre l'ordinateur
- IA simple mais pas idiote : elle gagne si elle peut, sinon elle bloque, sinon elle
  prend le centre puis les coins
- Score cumulé sur plusieurs parties

## Notions de C utilisées
| Notion | Où ? |
|---|---|
| Tableau à 2 dimensions | `char cases[3][3]` |
| `struct` passée par pointeur | `Plateau *p` |
| `const` sur un pointeur (lecture seule) | `plateau_gagnant(const Plateau *p)` |
| Copie d'une structure | `Plateau essai = *p;` dans l'IA |
| Fonctions `static` (privées au fichier) | `coup_gagnant`, `case_libre` |
| `#define` pour les constantes | `TAILLE`, `VIDE` |
| Opérateur ternaire `? :` | changement de joueur |

## Compiler et lancer
```bash
make run-morpion
```

## Pour aller plus loin
- Rendre l'IA **imbattable** avec l'algorithme **minimax** (récursivité).
- Plateau de taille N (4×4, alignement de 4).
