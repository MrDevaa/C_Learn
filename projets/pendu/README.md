# 🪢 Le pendu

Devine le mot mystère lettre par lettre. 7 erreurs et c'est perdu !

## Notions de C utilisées
| Notion | Où ? |
|---|---|
| Tableau de chaînes `const char *const MOTS[]` | liste de mots |
| `sizeof tab / sizeof tab[0]` | nombre d'éléments d'un tableau |
| Tableau de `bool` indexé par lettre (`lettre - 'A'`) | lettres trouvées |
| Caractères = nombres (`'A' + i`) | affichage des lettres |
| `toupper`, `strchr` | `<ctype.h>`, `<string.h>` |
| Paramètre de sortie (`bool *fin_entree`) | `jouer_partie()` |

## Compiler et lancer
```bash
make run-pendu
```

## Pour aller plus loin
- Charger les mots depuis un fichier `mots.txt` (leçon `08-fichiers`).
- Mode 2 joueurs : le premier saisit le mot (caché), le second devine.
