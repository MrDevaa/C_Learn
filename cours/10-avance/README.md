# Niveau 10 — Notions avancées

| Fichier | Contenu |
|---|---|
| `01_preprocesseur.c` | `#define`, macros sûres, `#if` / `#ifdef`, macros prédéfinies, `static inline` |
| `02_operations_bits.c` | `& \| ^ ~ << >>`, drapeaux (flags) |
| `03_arguments_main.c` | `argc` / `argv`, codes de retour, `stderr` |
| `04_gestion_erreurs.c` | Codes d'erreur, `errno`, `strerror`, pattern `goto nettoyage` |
| `05_nouveautes_c23.c` | `nullptr`, `constexpr`, `typeof`, `auto`, `[[nodiscard]]`, `0b1010`, `1'000'000` |

```bash
# depuis la racine du dépôt
./build/cours/10-avance/03_arguments_main bonjour 3 --majuscules
```

## Et après ?
- **Structures de données** : piles, files, arbres binaires, tables de hachage.
- **Algorithmes** : tris (fusion, rapide), recherche dichotomique, graphes.
- **Bibliothèques graphiques** : [raylib](https://www.raylib.com) (jeux 2D/3D très simple), SDL3.
- **Systèmes** : processus, threads (`<threads.h>`, pthreads), sockets réseau.
- **Embarqué** : Arduino, Raspberry Pi Pico, ESP32 — le C est roi dans ce domaine.
