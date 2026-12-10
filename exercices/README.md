# 🏋️ Exercices

Méthode conseillée : **essayez d'abord seul** (au moins 20 minutes), ensuite seulement
regardez la solution. Copiez le squelette ci-dessous dans un nouveau fichier
`exercices/mes_essais/exNN.c` (ce dossier est à vous).

```c
#include <stdio.h>

int main(void)
{
    /* ton code ici */
    return 0;
}
```

Compiler un exercice :
```bash
gcc -std=c17 -Wall -Wextra -Wpedantic exercices/mes_essais/ex01.c -o ex01 -lm
```

Légende : ⭐ facile · ⭐⭐ moyen · ⭐⭐⭐ difficile · ✅ solution fournie dans `solutions/`

---

## Niveau 1–2 : bases, conditions, boucles

| # | Énoncé | |
|---|---|---|
| 1 | Afficher une table de conversion °C → °F de -20 à 40, par pas de 10. | ⭐ ✅ |
| 2 | **FizzBuzz** de 1 à 30 (Fizz = multiple de 3, Buzz = de 5, FizzBuzz = des deux). | ⭐ ✅ |
| 2b | Demander un nombre et dire s'il est pair ou impair, positif ou négatif. | ⭐ |
| 2c | Demander une année et dire si elle est bissextile (divisible par 4, sauf par 100, sauf par 400). | ⭐ |
| 2d | Afficher un sapin d'étoiles de hauteur N (centré). | ⭐⭐ |
| 2e | Somme des chiffres d'un nombre (ex : 1234 → 10), avec `% 10` et `/ 10`. | ⭐⭐ |

## Niveau 3 : fonctions

| # | Énoncé | |
|---|---|---|
| 3 | **PGCD** de deux nombres (algorithme d'Euclide), en itératif et en récursif. | ⭐⭐ ✅ |
| 3b | Fonction `puissance(base, exposant)` sans utiliser `pow`. | ⭐ |
| 3c | Afficher tous les nombres premiers inférieurs à 1000 (fonction `est_premier`). | ⭐⭐ |
| 3d | Convertir un nombre décimal en binaire (récursif). | ⭐⭐ |

## Niveau 4 : tableaux et chaînes

| # | Énoncé | |
|---|---|---|
| 4 | Inverser une chaîne sur place ; tester si un mot est un **palindrome**. | ⭐⭐ ✅ |
| 5 | Min, max, moyenne et écart-type d'un tableau (renvoyer une `struct`). | ⭐⭐ ✅ |
| 6 | **Tri par sélection** puis **recherche dichotomique**. | ⭐⭐ ✅ |
| 6b | Compter les occurrences de chaque lettre d'une phrase (tableau de 26 cases). | ⭐⭐ |
| 6c | Chiffrement de **César** : décaler chaque lettre de N positions. | ⭐⭐ |

## Niveau 5–6 : pointeurs et mémoire

| # | Énoncé | |
|---|---|---|
| 6d | Fonction `void min_max(const int *t, size_t n, int *min, int *max)`. | ⭐⭐ |
| 6e | Fonction qui renvoie une **nouvelle** chaîne (malloc) = concaténation de deux chaînes. | ⭐⭐ |
| 8 | **Produit de matrices** allouées dynamiquement. | ⭐⭐⭐ ✅ |

## Niveau 7–8 : structures et fichiers

| # | Énoncé | |
|---|---|---|
| 7 | Compter lignes, mots et caractères d'un fichier (comme la commande `wc`). | ⭐⭐ ✅ |
| 7b | Struct `Date` + fonction qui calcule le nombre de jours entre deux dates. | ⭐⭐⭐ |
| 7c | Gestion de notes : saisir des élèves (nom + 3 notes), sauvegarder dans un fichier, recharger. | ⭐⭐⭐ |
| 7d | Pile (stack) avec liste chaînée : `empiler`, `depiler`, `sommet`, `est_vide`. | ⭐⭐⭐ |

## Défis (mini-projets)

- 🎲 **Jeu de dés « 421 »** ou **Yahtzee** simplifié.
- 🐍 **Snake** en console (plus facile avec la bibliothèque [raylib](https://www.raylib.com)).
- 💣 **Démineur** : grille 2D, récursivité pour révéler les cases vides.
- 🔴🟡 **Puissance 4** : comme le morpion, en 7×6, avec la gravité !
- 🧬 **Jeu de la vie** de Conway.
- 🏦 **Gestion de compte bancaire** avec historique dans un fichier.
