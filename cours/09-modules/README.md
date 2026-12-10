# Niveau 9 — Programmes en plusieurs fichiers

```
main.c ──#include──> geometrie.h <──#include── geometrie.c
   │                                                │
   └─ gcc -c ─> main.o          gcc -c ─> geometrie.o
                      \                 /
                       └── éditeur de liens ──> programme(.exe)
```

| Fichier | Rôle |
|---|---|
| `geometrie.h` | **Interface** : types + prototypes, protégés par `#ifndef` |
| `geometrie.c` | **Implémentation** ; tout ce qui est privé est `static` |
| `main.c` | Utilise le module via `#include "geometrie.h"` |

```bash
gcc -std=c17 -Wall -Wextra main.c geometrie.c -o programme
```

## Bonnes pratiques
- Un module = un `.h` + un `.c` avec le même nom.
- **Jamais** de définition de fonction ni de variable dans un `.h` (sauf `static inline`).
- Préfixer les fonctions par le nom du module (`rectangle_aire`, `carnet_ajouter`…) :
  le C n'a pas d'espaces de noms.
- Un `.h` inclut tout ce dont il a besoin, et rien de plus.

Tous les projets de `projets/` suivent cette organisation.
