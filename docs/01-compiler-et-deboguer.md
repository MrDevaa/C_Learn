# ⚙️ Compiler, exécuter, déboguer

## 1. Ce qui se passe quand on compile

```
 fichier.c ──► préprocesseur ──► compilateur ──► assembleur ──► éditeur de liens ──► programme
             (#include,         (C → assembleur)  (→ fichier.o)  (relie les .o et les
              #define)                                             bibliothèques)
```

Voir chaque étape :
```bash
gcc -E hello.c -o hello.i   # après le préprocesseur
gcc -S hello.c -o hello.s   # code assembleur
gcc -c hello.c -o hello.o   # fichier objet
gcc hello.o -o hello        # édition de liens -> exécutable
```

## 2. La commande de compilation recommandée

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -Wshadow -g fichier.c -o programme
```

| Option | Rôle |
|---|---|
| `-std=c17` | Norme du langage (C17 : partout ; `-std=c23` : la plus récente) |
| `-Wall -Wextra` | Active la plupart des **avertissements**. Indispensable ! |
| `-Wpedantic` | Signale ce qui n'est pas du C standard |
| `-Wshadow` | Signale une variable qui en cache une autre |
| `-Werror` | Transforme les avertissements en erreurs (bien en équipe / CI) |
| `-g` | Ajoute les infos de débogage (pour gdb) |
| `-O0` / `-O2` | Pas d'optimisation (debug) / optimisé (version finale) |
| `-fsanitize=address,undefined` | Détecte les bugs mémoire à l'exécution (Linux/macOS) |
| `-o nom` | Nom de l'exécutable produit |
| `-lm` | Lie la bibliothèque mathématique (`sqrt`, `pow`… sous Linux) |
| `-I dossier` | Où chercher les `#include "..."` |

> 💡 **Un avertissement est presque toujours un vrai bug.** Le code de ce dépôt
> compile sans **aucun** avertissement : gardez cette exigence.

## 3. Le Makefile

`make` lit le fichier `Makefile` et ne recompile que ce qui a changé.

```bash
make                 # tout compiler (dans build/)
make cours           # seulement les leçons
make projets         # seulement les jeux
make test            # tests unitaires
make run-pendu       # compiler + lancer un projet
make RELEASE=1       # version optimisée
make SANITIZE=1      # avec AddressSanitizer (Linux/macOS/WSL)
make CC=clang        # avec Clang
make clean           # tout effacer
```

Un Makefile minimal pour un petit projet :
```make
CC      = gcc
CFLAGS  = -std=c17 -Wall -Wextra -Wpedantic -g
OBJETS  = main.o jeu.o

jeu: $(OBJETS)
	$(CC) $(CFLAGS) $(OBJETS) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJETS) jeu
```
(⚠️ les lignes de commande commencent par une **tabulation**, pas des espaces.)

### Et CMake ?
Pour les projets plus gros ou multi-plateformes, l'outil standard en 2026 est **CMake** :
```cmake
cmake_minimum_required(VERSION 3.20)
project(MonJeu C)
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
add_executable(jeu src/main.c src/jeu.c)
target_compile_options(jeu PRIVATE -Wall -Wextra -Wpedantic)
```
```bash
cmake -S . -B build && cmake --build build
```

## 4. Déboguer avec gdb

```bash
gcc -g -O0 programme.c -o programme
gdb ./programme
```

| Commande gdb | Effet |
|---|---|
| `break main` (`b main`) | Point d'arrêt au début de `main` |
| `break fichier.c:42` | Point d'arrêt ligne 42 |
| `run` (`r`) | Lancer le programme |
| `next` (`n`) | Ligne suivante (sans entrer dans les fonctions) |
| `step` (`s`) | Ligne suivante en entrant dans les fonctions |
| `print x` (`p x`) | Afficher une variable |
| `display x` | Afficher `x` à chaque pas |
| `backtrace` (`bt`) | Pile des appels (où a-t-on planté ?) |
| `continue` (`c`) | Continuer jusqu'au prochain point d'arrêt |
| `quit` (`q`) | Quitter |

Dans VS Code : cliquez à gauche d'un numéro de ligne (point rouge), puis sur le bouton ▷
*Debug C/C++ File* en haut à droite.

## 5. Traquer les bugs mémoire

**Sanitizers** (Linux, macOS, WSL) — le plus simple et le plus efficace :
```bash
gcc -g -fsanitize=address,undefined programme.c -o programme
./programme   # en cas de bug : rapport précis avec numéro de ligne
```

**Valgrind** (Linux, WSL) :
```bash
valgrind --leak-check=full ./programme
```

**Analyse statique** (trouve des bugs sans exécuter) :
```bash
gcc -fanalyzer programme.c          # GCC 10+
clang-tidy programme.c --           # LLVM
cppcheck --enable=all programme.c
```

## 6. Formater automatiquement le code

Le fichier `.clang-format` du dépôt définit le style. Pour formater :
```bash
clang-format -i fichier.c
```
Dans VS Code : **Shift+Alt+F**.
