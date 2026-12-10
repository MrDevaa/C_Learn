# ✨ Les bonnes pratiques du C en 2026

Le C donne un contrôle total… y compris celui de se tirer une balle dans le pied.
Ces règles éliminent la grande majorité des bugs. Tout le code du dépôt les respecte.

---

## 1. Compilation : laisser le compilateur vous aider

- ✅ Toujours compiler avec **`-Wall -Wextra -Wpedantic`** (et viser **zéro** avertissement).
- ✅ Choisir explicitement la norme : **`-std=c17`** (compatible partout) ou **`-std=c23`**
  (la plus récente, GCC 14+ / Clang 18+ ; voir `cours/10-avance/05_nouveautes_c23.c`).
- ✅ Pendant le développement : **`-g -fsanitize=address,undefined`** (Linux/macOS/WSL).
- ✅ Utiliser un **analyseur statique** de temps en temps : `gcc -fanalyzer`, `clang-tidy`, `cppcheck`.
- ✅ Formater automatiquement avec **clang-format** (fini les débats de style).

## 2. Variables et types

- ✅ **Toujours initialiser** ses variables : `int total = 0;`
- ✅ Déclarer les variables **au plus près** de leur utilisation, dans la plus petite portée :
  `for (int i = 0; ...)`.
- ✅ `const` partout où une valeur ne change pas (variables, paramètres pointeurs).
- ✅ `size_t` pour les tailles et les indices de tableaux (affiché avec `%zu`).
- ✅ `<stdint.h>` (`int32_t`, `uint8_t`…) quand la taille exacte compte (fichiers, réseau, matériel).
- ✅ `<stdbool.h>` / `bool` pour les booléens (mot-clé natif en C23).
- ✅ `double` plutôt que `float` par défaut ; **ne jamais comparer deux réels avec `==`**.
- ❌ Pas de « nombres magiques » : `#define MAX_JOUEURS 4` ou `enum { MAX_JOUEURS = 4 };`.
- ❌ Éviter les variables **globales modifiables**.

## 3. Lire le clavier et les chaînes

- ✅ Lire avec **`fgets`**, convertir avec **`strtol` / `strtod`** en vérifiant les erreurs
  (voir `projets/commun/saisie.c`).
- ✅ Construire des chaînes avec **`snprintf(buf, sizeof buf, ...)`**.
- ❌ **Jamais `gets`** (supprimée du langage depuis C11 tant elle est dangereuse).
- ❌ Éviter `scanf("%d")` sans vérifier son retour, et `scanf("%s")` sans taille max.
- ❌ Éviter `strcpy`, `strcat`, `sprintf` (pas de contrôle de taille).
- ✅ `toupper((unsigned char)c)` : les fonctions de `<ctype.h>` exigent ce cast.

## 4. Pointeurs et mémoire

- ✅ Tout pointeur est initialisé (adresse valide ou `NULL`).
- ✅ **Vérifier le retour de `malloc`/`calloc`/`realloc`** (peut être `NULL`).
- ✅ Écrire `malloc(n * sizeof *ptr)` plutôt que `malloc(n * sizeof(int))`.
- ✅ `realloc` dans une **variable temporaire** (sinon fuite si échec).
- ✅ **Un `malloc` = un `free`**, et définir clairement *qui* libère (le documenter dans le `.h`).
- ✅ Après `free(p)`, faire `p = NULL;`.
- ❌ Ne jamais renvoyer l'adresse d'une variable locale.
- ✅ Passer **la taille avec chaque tableau** : `void f(const int *t, size_t n)`.

## 5. Fonctions et organisation du code

- ✅ Une fonction = **une responsabilité**, courte, avec un nom explicite (verbe : `calculer_score`).
- ✅ `static` pour toute fonction/variable utilisée dans un seul fichier.
- ✅ `int main(void)` et `f(void)` pour « aucun paramètre ».
- ✅ **Séparer la logique de l'affichage** : la logique devient testable (voir `tests/`).
- ✅ Un module = `module.h` (interface, avec *include guard*) + `module.c` (implémentation).
- ✅ Préfixer les fonctions publiques par le nom du module : `carnet_ajouter`, `plateau_jouer`.
- ✅ Toujours des **accolades** `{ }` pour `if`, `for`, `while`, même sur une ligne.
- ✅ Un `default:` dans chaque `switch`… sauf sur un `enum` où l'on veut que `-Wall`
  signale un cas oublié.

## 6. Gestion des erreurs

- ✅ **Vérifier toutes les valeurs de retour** : `fopen`, `malloc`, `fgets`, `scanf`, `fclose`…
- ✅ Renvoyer un code d'erreur (`bool`, `enum`) et passer le résultat par pointeur.
- ✅ Messages d'erreur sur **`stderr`**, avec `perror()` ou `strerror(errno)`.
- ✅ `main` renvoie `EXIT_SUCCESS` ou `EXIT_FAILURE`.
- ✅ Pattern **`goto nettoyage`** pour libérer plusieurs ressources proprement
  (`cours/10-avance/04_gestion_erreurs.c`).
- ✅ `assert()` pour vérifier les **hypothèses du programmeur** (pas les saisies utilisateur).

## 7. Nommage et style (conventions de ce dépôt)

| Élément | Convention | Exemple |
|---|---|---|
| Variables, fonctions | `snake_case` | `nombre_essais`, `jeu_comparer()` |
| Types (`struct`, `enum`) | `PascalCase` | `Plateau`, `CalculStatut` |
| Constantes, macros | `MAJUSCULES` | `TAILLE_MAX`, `ERREURS_MAX` |
| Fichiers | `snake_case.c` | `table_multiplication.c` |

- Indentation de 4 espaces, lignes ≤ 100 caractères (voir `.clang-format` et `.editorconfig`).
- Commentez le **pourquoi**, pas le *quoi* évident.

## 8. Outils et workflow modernes

- ✅ **Git** : commits petits et fréquents, messages clairs ; ne jamais versionner les
  exécutables (voir `.gitignore`).
- ✅ **Tests unitaires** (`make test`) ; frameworks : Unity, CMocka, Criterion, µnit.
- ✅ **Intégration continue** (plus tard, en équipe) : un service comme GitHub Actions
  recompile et relance les tests automatiquement à chaque `git push`.
- ✅ Un **système de build** : Make pour débuter, **CMake** (ou Meson) ensuite.
- ✅ **clangd** dans l'éditeur : erreurs en direct, autocomplétion, navigation.

## 9. Sécurité : le C dans le monde de 2026

Le C reste incontournable (noyaux Linux/Windows, embarqué, bases de données, interpréteurs
Python/PHP…), mais ~70 % des failles de sécurité des grands logiciels viennent d'erreurs
mémoire. D'où l'importance :
- des **sanitizers** et de l'**analyse statique** ;
- des options de durcissement en production : `-O2 -D_FORTIFY_SOURCE=3 -fstack-protector-strong` ;
- de ne **jamais faire confiance aux entrées** (clavier, fichiers, réseau) : toujours vérifier
  les tailles et les conversions.

> Pour aller plus loin : le **SEI CERT C Coding Standard** (règles de codage sûr, gratuit en ligne).
