# Niveau 6 — La mémoire dynamique

| Fichier | Contenu |
|---|---|
| `01_malloc_free.c` | Pile vs tas, `malloc`, `calloc`, `free`, les 4 erreurs classiques |
| `02_tableau_dynamique.c` | Tableau extensible avec `realloc` (le pattern sûr) |

**Vérifier sa mémoire** (Linux / macOS / WSL) :
```bash
gcc -g -fsanitize=address,undefined 01_malloc_free.c -o prog && ./prog
valgrind --leak-check=full ./prog
```

**Mini-projet du niveau :** `projets/carnet_contacts`.
