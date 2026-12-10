# Niveau 1 — Les bases

| Fichier | Contenu |
|---|---|
| `01_hello.c` | Structure d'un programme, `main`, `printf`, commentaires |
| `02_variables_types.c` | `int`, `double`, `char`, `bool`, `const`, `sizeof`, `<stdint.h>` |
| `03_operateurs.c` | `+ - * / %`, `+=`, `++`, comparaisons, `&& \|\| !`, priorités |
| `04_entrees_sorties.c` | Lire le clavier avec `fgets` + `strtol` (et pourquoi éviter `scanf`) |

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic 01_hello.c -o hello
./hello
```

**Mini-projet du niveau :** convertisseur °C → °F (formule : F = C × 9/5 + 32).
