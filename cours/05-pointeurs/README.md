# Niveau 5 — Les pointeurs

C'est **la** notion qui fait peur… et qui rend le C si puissant. Prenez votre temps,
relancez les exemples, dessinez les cases mémoire sur papier !

| Fichier | Contenu |
|---|---|
| `01_pointeurs.c` | `&`, `*`, `NULL`, échange de variables, plusieurs retours, `const` |
| `02_pointeurs_tableaux.c` | Tableau = pointeur, `*(p + i)`, arithmétique, parcours |
| `03_pointeurs_fonctions.c` | Pointeurs de fonctions, `typedef`, `qsort` |

```
   x                  p
 +-----+           +---------+
 |  42 |  <------- | &x      |
 +-----+           +---------+
 adresse 0x1000     contient 0x1000
```
