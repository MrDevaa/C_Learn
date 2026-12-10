# 📖 Le cours, de A à Z

Chaque leçon est **un fichier `.c` autonome et commenté** : lisez-le de haut en bas,
compilez-le, exécutez-le, puis **modifiez-le** pour voir ce qui change. C'est comme ça
qu'on apprend.

```bash
# compiler une leçon
gcc -std=c17 -Wall -Wextra -Wpedantic cours/01-bases/01_hello.c -o hello
./hello

# ou tout compiler d'un coup (les exécutables vont dans build/cours/...)
make cours
./build/cours/01-bases/01_hello
```

## Parcours

| Niveau | Dossier | Notions | Projet associé |
|---|---|---|---|
| 1 | [`01-bases`](01-bases) | `main`, `printf`, variables, types, opérateurs, lire le clavier | — |
| 2 | [`02-controle`](02-controle) | `if`, `switch`, `for`, `while`, `do…while` | 🎯 Nombre mystère, ✖️ Tables |
| 3 | [`03-fonctions`](03-fonctions) | Fonctions, portée, `static`, récursivité | ✊ Pierre-feuille-ciseaux |
| 4 | [`04-tableaux-chaines`](04-tableaux-chaines) | Tableaux, chaînes, matrices | 🪢 Pendu, ❌⭕ Morpion |
| 5 | [`05-pointeurs`](05-pointeurs) | Pointeurs, arithmétique, pointeurs de fonctions, `qsort` | 🧮 Calculatrice |
| 6 | [`06-memoire`](06-memoire) | `malloc`, `free`, `realloc`, tableau dynamique | — |
| 7 | [`07-structures`](07-structures) | `struct`, `enum`, `union`, liste chaînée | 📇 Carnet de contacts |
| 8 | [`08-fichiers`](08-fichiers) | Fichiers texte et binaires | 📇 Carnet de contacts |
| 9 | [`09-modules`](09-modules) | Plusieurs fichiers `.c` / `.h`, compilation séparée | tous les projets |
| 10 | [`10-avance`](10-avance) | Préprocesseur, bits, `argc/argv`, erreurs, **C23** | — |

Après chaque niveau : faites les exercices correspondants dans [`../exercices`](../exercices).

## Conseils
- Tapez le code vous-même plutôt que de le copier : les doigts apprennent aussi.
- Lisez **attentivement** les messages du compilateur : il est votre meilleur prof.
- Bloqué ? Voir [`docs/03-erreurs-frequentes.md`](../docs/03-erreurs-frequentes.md).
