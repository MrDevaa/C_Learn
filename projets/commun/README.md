# `commun/` — code partagé entre les projets

Plutôt que de recopier le même code dans chaque jeu, on le met **une seule fois**
ici et chaque projet l'inclut. C'est le principe **DRY** (*Don't Repeat Yourself*).

| Fichier | Rôle |
|---|---|
| `saisie.h` / `saisie.c` | Lire le clavier **sans bug** : `fgets` + `strtol` au lieu de `scanf` |
| `aleatoire.h` / `aleatoire.c` | Initialiser et tirer des nombres aléatoires |

Pour compiler un projet qui l'utilise, on ajoute le dossier aux chemins
d'inclusion (`-I`) et on compile ses `.c` avec le projet :

```bash
gcc -std=c17 -Wall -Wextra -Iprojets/commun projets/morpion/src/*.c projets/commun/*.c -o morpion
```
