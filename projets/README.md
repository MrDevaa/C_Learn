# 🎮 Les projets

Des programmes complets, organisés comme de vrais projets : un dossier `src/`, la
**logique séparée de l'affichage**, et du code partagé dans [`commun/`](commun).

| Projet | Difficulté | Notions principales |
|---|---|---|
| [🎯 Nombre mystère](nombre_mystere) | ⭐ | boucles, conditions, aléatoire, `enum`, `struct` |
| [✖️ Tables de multiplication](table_multiplication) | ⭐ | boucles imbriquées, `printf` formaté, menu, `time` |
| [✊ Pierre-feuille-ciseaux](pierre_feuille_ciseaux) | ⭐ | `enum`, modulo, fonctions |
| [🧮 Calculatrice](calculatrice) | ⭐⭐ | `double`, analyse de texte, codes d'erreur, `<math.h>` |
| [🪢 Pendu](pendu) | ⭐⭐ | chaînes, tableaux de `bool`, caractères |
| [❌⭕ Morpion](morpion) | ⭐⭐ | tableau 2D, `struct`, petite IA |
| [📇 Carnet de contacts](carnet_contacts) | ⭐⭐⭐ | `malloc`/`realloc`/`free`, fichiers, structures |

## Lancer un projet
```bash
make run-nombre_mystere
make run-morpion
make run-calculatrice
# ... (nom du dossier après "run-")
```
Windows sans make : `.\scripts\build.ps1 -Run morpion`

## Structure type d'un projet
```
morpion/
├── README.md       règles, notions utilisées, idées d'amélioration
└── src/
    ├── main.c      affichage, clavier, enchaînement (le "quoi montrer")
    ├── morpion.h   interface de la logique (le "quoi faire")
    └── morpion.c   implémentation de la logique, testée dans tests/
```
