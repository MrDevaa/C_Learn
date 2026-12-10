# 🧮 Calculatrice

Une calculatrice en ligne de commande : on tape une expression, elle affiche
le résultat.

```
> 12 * 3.5
= 42
> 7 / 0
Erreur : division par zero
> sqrt 2
= 1.41421
> 2 ^ 10
= 1024
> h
  #1 = 42
  #2 = 1.41421
  #3 = 1024
```

## Notions de C utilisées
| Notion | Où ? |
|---|---|
| `double`, `%g` | nombres à virgule |
| `enum` pour les codes d'erreur | `CalculStatut` |
| Retour par pointeur (`double *resultat`) | toutes les fonctions de `calcul.c` |
| `strtod`, `strcmp`, `strncmp`, `sscanf` | analyse du texte tapé |
| Bibliothèque mathématique `<math.h>` | `sqrt`, `pow`, `fmod` (lier avec `-lm`) |
| Tableau circulaire avec `%` | l'historique |
| Tests unitaires | `tests/test_calcul.c` |

## Compiler et lancer
```bash
make run-calculatrice
```
À la main, **n'oubliez pas `-lm`** sous Linux (bibliothèque mathématique) :
```bash
gcc -std=c17 -Wall -Wextra -Iprojets/commun projets/calculatrice/src/*.c projets/commun/*.c -o calculatrice -lm
```

## Pour aller plus loin
- Gérer des expressions complètes avec priorités : `2 + 3 * 4` (algorithme
  *shunting-yard* de Dijkstra, ou analyseur récursif descendant).
- Mot-clé `ans` pour réutiliser le dernier résultat.
