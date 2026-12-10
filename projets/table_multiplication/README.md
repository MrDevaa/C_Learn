# ✖️ Tables de multiplication

Un programme pour **réviser** ses tables : affichage d'une table, de la grille
complète, et quiz chronométré avec score.

## Notions de C utilisées
| Notion | Où ? |
|---|---|
| Boucles `for` imbriquées | `afficher_grille()` |
| Formatage `printf` : `%2d`, `%4d`, `%%` | alignement des colonnes, pourcentage |
| `switch` / `case` / `break` | menu principal |
| `time()` et `difftime()` | chronomètre du quiz |
| Menu en boucle infinie `for (;;)` + sortie | boucle principale |

## Compiler et lancer
```bash
make run-table_multiplication
```

## Pour aller plus loin
- Mémoriser les erreurs et reposer les questions ratées à la fin.
- Mode « contre la montre » : le plus de bonnes réponses en 60 secondes.
