# 🎯 Nombre mystère

L'ordinateur choisit un nombre au hasard, tu dois le deviner. À chaque essai
il te dit « c'est plus » ou « c'est moins ».

![Exemple](exemple.png)

## Fonctionnalités
- 3 niveaux de difficulté (intervalle et nombre d'essais différents)
- Saisie protégée : taper `abc` ne fait pas planter le jeu
- Meilleur score de la session, possibilité de rejouer

## Notions de C utilisées
| Notion | Où ? |
|---|---|
| `enum` | `Comparaison` dans `jeu.h` |
| `struct` + tableau de structures | `Difficulte`, `DIFFICULTES[]` |
| `extern` / `const` | partage du tableau entre `jeu.c` et `main.c` |
| `switch` sur un `enum` | `jeu_partie()` |
| boucle `for`, `while` | essais, rejouer |
| `snprintf` | construire le texte de l'invite sans dépassement |
| Séparation logique / affichage | `jeu.c` est testé par `tests/test_nombre_mystere.c` |

## Compiler et lancer
Depuis la racine du dépôt :
```bash
make run-nombre_mystere
```
ou à la main :
```bash
gcc -std=c17 -Wall -Wextra -Iprojets/commun projets/nombre_mystere/src/*.c projets/commun/*.c -o nombre_mystere
./nombre_mystere
```

## Pour aller plus loin
- Sauvegarder le meilleur score dans un fichier (voir la leçon `cours/08-fichiers`).
- Mode 2 joueurs : un joueur choisit le nombre, l'autre devine.
- Faire deviner l'ordinateur : c'est toi qui choisis, il doit trouver par **dichotomie**
  (au maximum 7 essais pour 1–100 !).
