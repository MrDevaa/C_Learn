# 🚀 Apprendre le C de A à Z (édition 2026)

Un dépôt pour **apprendre le langage C en partant de zéro** : installation, cours
progressif en fichiers commentés, exercices corrigés, et de **vrais petits jeux**
écrits avec les bonnes pratiques actuelles.

```
 1. Installer   →   2. Suivre le cours   →   3. Faire les exercices   →   4. Coder les jeux
   docs/                cours/                   exercices/                   projets/
```

---

## 🛠️ Étape 0 : installer le C sur ton ordinateur

Pour programmer en C, il faut un **compilateur** : il transforme ton code `.c` en programme
qu'on peut lancer. Le projet fournit un **script qui installe tout automatiquement**.

### 🪟 Windows
1. Ouvre **PowerShell** dans le dossier du projet (dans l'Explorateur : clic droit → *Ouvrir dans le Terminal*).
2. Lance :
   ```powershell
   powershell -ExecutionPolicy Bypass -File .\scripts\installer-windows.ps1
   ```
3. Attends la fin (5 à 15 min), puis **ferme et rouvre** VS Code et le terminal.

Le script installe **MSYS2** puis **GCC** (compilateur), **GDB** (débogueur) et **make**,
et les ajoute au PATH.

### 🍎 macOS / 🐧 Linux (et WSL)
```bash
sh scripts/installer-linux-macos.sh
```
Le script reconnaît ton système (macOS, Ubuntu/Debian, Fedora, Arch, openSUSE) et installe
le compilateur, `make` et le débogueur.

### ✅ Vérifier que ça marche
```bash
gcc --version      # affiche la version de GCC
make test          # compile le projet et lance les tests
```

Si le message est *« gcc n'est pas reconnu »*, rouvre le terminal. Ça ne marche toujours
pas, ou tu préfères tout installer à la main ? Le guide pas à pas avec toutes les
explications (et la configuration de VS Code) est ici :
👉 **[`docs/00-installation.md`](docs/00-installation.md)**

---

## 🗂️ Organisation du dépôt

```
.
├── README.md                  ← vous êtes ici
├── Makefile                   ← compile tout : make / make test / make run-morpion
│
├── docs/                      📘 GUIDES
│   ├── 00-installation.md         installer GCC + VS Code (Windows, macOS, Linux)
│   ├── 01-compiler-et-deboguer.md gcc, options, make, gdb, sanitizers
│   ├── 02-bonnes-pratiques.md     les règles du C moderne (2026)
│   ├── 03-erreurs-frequentes.md   messages d'erreur et solutions
│   └── 04-ressources.md           livres, sites, suite du parcours
│
├── cours/                     📖 LEÇONS (1 fichier .c = 1 notion, à lire et exécuter)
│   ├── 01-bases/                  hello world, variables, opérateurs, clavier
│   ├── 02-controle/               if, switch, boucles
│   ├── 03-fonctions/              fonctions, portée, récursivité
│   ├── 04-tableaux-chaines/       tableaux, chaînes, matrices
│   ├── 05-pointeurs/              pointeurs, arithmétique, pointeurs de fonctions
│   ├── 06-memoire/                malloc, free, realloc
│   ├── 07-structures/             struct, enum, union, liste chaînée
│   ├── 08-fichiers/               fichiers texte et binaires
│   ├── 09-modules/                programme en plusieurs fichiers .c / .h
│   └── 10-avance/                 préprocesseur, bits, argc/argv, erreurs, C23
│
├── exercices/                 🏋️ ÉNONCÉS + solutions/ + mes_essais/ (votre espace)
│
├── projets/                   🎮 JEUX ET APPLICATIONS COMPLETS
│   ├── commun/                    code partagé : saisie sécurisée, aléatoire
│   ├── nombre_mystere/            🎯 devine le nombre (3 difficultés, record)
│   ├── table_multiplication/      ✖️ affichage + quiz chronométré
│   ├── pierre_feuille_ciseaux/    ✊ contre l'ordinateur
│   ├── calculatrice/              🧮 expressions, erreurs, historique
│   ├── pendu/                     🪢 avec dessin ASCII
│   ├── morpion/                   ❌⭕ 2 joueurs ou contre une IA
│   └── carnet_contacts/           📇 mémoire dynamique + sauvegarde fichier
│
├── tests/                     🧪 tests unitaires de la logique des jeux (make test)
├── scripts/
│   ├── installer-windows.ps1      🛠️ installe GCC + make + gdb sous Windows (MSYS2)
│   ├── installer-linux-macos.sh   🛠️ idem pour Linux, macOS et WSL
│   └── build.ps1                  🪟 compilation sous Windows sans make
├── .clang-format              formatage automatique du code
├── .editorconfig              style commun à tous les éditeurs
└── .gitignore                 les exécutables ne sont jamais versionnés
```

---

## ⚡ Démarrage rapide

**1. Installer un compilateur** → voir l'**Étape 0** plus haut
(un script le fait pour toi).

**2. Vérifier :**
```bash
gcc --version
```

**3. Compiler et lancer :**
```bash
make                       # compile tout dans build/
make test                  # lance les tests unitaires
make run-nombre_mystere    # joue au nombre mystère !
```

Sous Windows, sans `make` :
```powershell
.\scripts\build.ps1 -Run nombre_mystere
```

Ou un seul fichier, à la main :
```bash
gcc -std=c17 -Wall -Wextra -Wpedantic cours/01-bases/01_hello.c -o hello
./hello
```

---

## 🧭 Parcours conseillé

| Étape | À lire / faire | Projet pour pratiquer |
|---|---|---|
| 1 | `cours/01-bases` | — |
| 2 | `cours/02-controle` + exercices 1–2 | 🎯 nombre mystère, ✖️ tables |
| 3 | `cours/03-fonctions` + exercice 3 | ✊ pierre-feuille-ciseaux |
| 4 | `cours/04-tableaux-chaines` + exercices 4–6 | 🪢 pendu, ❌⭕ morpion |
| 5 | `cours/05-pointeurs` | 🧮 calculatrice |
| 6 | `cours/06-memoire` + exercice 8 | — |
| 7 | `cours/07-structures`, `cours/08-fichiers` + exercice 7 | 📇 carnet de contacts |
| 8 | `cours/09-modules` → relire la structure des projets | tous |
| 9 | `cours/10-avance` + [`docs/02-bonnes-pratiques.md`](docs/02-bonnes-pratiques.md) | les défis de `exercices/` |

> 💡 **La méthode :** lire la leçon → la compiler → l'exécuter → **la modifier** →
> casser volontairement le code pour lire les erreurs du compilateur.

---

## ✅ Les bonnes pratiques appliquées partout

- Compilation stricte : `-std=c17 -Wall -Wextra -Wpedantic -Wshadow` — **zéro avertissement**
- Saisie clavier robuste (`fgets` + `strtol`), jamais de `gets` ni de `scanf` non vérifié
- Chaînes construites avec `snprintf`, tailles toujours vérifiées
- Chaque `malloc` est vérifié et a son `free`
- Logique séparée de l'affichage → **testée automatiquement**
- Code découpé en modules `.h` / `.c`, fonctions courtes, `static` et `const`
- Formatage automatique (`.clang-format`) et style commun (`.editorconfig`)

Détails et explications : [`docs/02-bonnes-pratiques.md`](docs/02-bonnes-pratiques.md).

---

## 🧰 Commandes `make`

| Commande | Effet |
|---|---|
| `make` | Compile cours, exercices et projets dans `build/` |
| `make cours` / `make exercices` / `make projets` | Compile une partie seulement |
| `make test` | Compile et exécute les tests unitaires |
| `make run-<projet>` | Compile et lance un projet (ex : `make run-pendu`) |
| `make RELEASE=1` | Version optimisée |
| `make SANITIZE=1` | Détection des bugs mémoire (Linux / macOS / WSL) |
| `make CC=clang` | Utiliser Clang |
| `make clean` | Supprime `build/` |
