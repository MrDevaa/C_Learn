# 🐛 Erreurs fréquentes (et comment les corriger)

## Erreurs d'installation

| Message | Cause / solution |
|---|---|
| `gcc : le terme 'gcc' n'est pas reconnu` / `command not found` | GCC n'est pas dans le PATH. Refaire l'étape 3 de [l'installation](00-installation.md), puis **rouvrir** le terminal et VS Code. |
| `make : commande introuvable` | Windows : `pacman -S make` dans MSYS2 et ajouter `C:\msys64\usr\bin` au PATH, ou utiliser `scripts\build.ps1`. |
| `Permission denied` en relançant la compilation (Windows) | Le programme tourne encore : fermez-le avant de recompiler. |
| Les accents s'affichent mal (`Ã©`) | Console Windows pas en UTF-8. Lancez `chcp 65001` ou évitez les accents dans les `printf` (choix fait dans ce dépôt). |
| L'antivirus bloque l'exécutable | Faux positif fréquent sur les petits `.exe` : ajoutez une exclusion pour le dossier du projet. |

## Erreurs de compilation

| Message | Cause / solution |
|---|---|
| `expected ';' before ...` | Point-virgule oublié sur la ligne **précédente**. |
| `implicit declaration of function 'printf'` | `#include <stdio.h>` manquant (ou fonction utilisée avant son prototype). |
| `undefined reference to 'ma_fonction'` | Erreur de **l'éditeur de liens** : le `.c` qui la définit n'est pas compilé avec le reste (`gcc main.c module.c`). |
| `undefined reference to 'sqrt'` | Ajouter **`-lm`** à la fin de la commande (Linux). |
| `undefined reference to 'WinMain'` / `'main'` | Le fichier compilé n'a pas de fonction `main` (ou faute de frappe). |
| `conflicting types for ...` | Le prototype et la définition ne correspondent pas. |
| `format '%d' expects argument of type 'int', but argument has type 'double'` | Mauvais spécificateur : `%f` pour `double`, `%zu` pour `size_t`, `%ld` pour `long`. |
| `comparison of integer expressions of different signedness` | Comparaison `int` / `size_t` : utiliser `size_t` pour l'indice. |
| `suggest parentheses around assignment used as truth value` | Vous avez écrit `if (x = 5)` au lieu de `if (x == 5)`. |
| `control reaches end of non-void function` | Il manque un `return` dans une fonction qui doit renvoyer une valeur. |
| `unused variable 'x'` | Variable déclarée mais inutilisée : supprimez-la. |

## Erreurs à l'exécution

| Symptôme | Cause probable |
|---|---|
| `Segmentation fault` / le programme se ferme sans rien dire | Accès mémoire invalide : pointeur `NULL` ou non initialisé, indice hors du tableau, `free` en double. → Compiler avec `-g -fsanitize=address` ou lancer dans gdb puis `bt`. |
| Boucle infinie après avoir tapé une lettre | `scanf("%d")` qui échoue en boucle. → Utiliser `fgets` + `strtol` (`projets/commun/saisie.c`). |
| Une lecture est « sautée » | Un `\n` laissé par `scanf` est lu par le `fgets` suivant. Même solution. |
| Valeurs bizarres (`-858993460`, `32767`…) | Variable **non initialisée**. |
| `7 / 2` donne `3` | Division **entière** : écrire `7.0 / 2` ou `(double)a / b`. |
| `0.1 + 0.2 != 0.3` | Normal : les réels sont approximés. Comparer avec une tolérance `fabs(a - b) < 1e-9`. |
| Le nombre aléatoire est toujours le même | `srand(time(NULL))` oublié… ou appelé **dans** la boucle au lieu d'une seule fois. |
| Les chaînes comparées avec `==` ne sont jamais égales | `==` compare les adresses : utiliser `strcmp(a, b) == 0`. |
| La fenêtre de la console se ferme immédiatement | Lancer le programme **depuis un terminal** plutôt qu'en double-cliquant dessus. |

## La méthode pour déboguer

1. **Lire le premier message d'erreur** (les suivants en découlent souvent), avec son numéro de ligne.
2. **Reproduire** le bug avec l'entrée la plus simple possible.
3. Ajouter des `printf` temporaires **ou mieux** utiliser le débogueur (bouton ▷ *Debug C/C++ File* dans VS Code, ou gdb).
4. Activer les sanitizers : `make clean && make SANITIZE=1`.
5. Expliquer son code ligne par ligne à voix haute (la méthode du **canard en plastique** 🦆).
