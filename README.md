# Jeu du Devin (Nombre Mystère)

## Exemple

![Logo du projet](exemple.png)


## Description

Ce projet est une implémentation simple en langage C du célèbre jeu du "nombre mystère".  
Le programme génère un nombre aléatoire entre 1 et 100, et le joueur doit le deviner en recevant des indices ("C'est plus" ou "C'est moins") jusqu'à ce qu'il trouve le bon nombre.  
Le nombre d'essais est comptabilisé et affiché à la fin.

---

## Structure du projet

```bash
nombre_mystere/
|          SRC/
|           ├── main.c # Point d'entrée du programme, contient la boucle principale
|           ├── game.c # Implémentation des fonctions du jeu (génération nombre, vérification)
|           ├── game.h # Déclarations des fonctions du jeu
├── Makefile # Fichier pour automatiser la compilation
└── README.md # Ce fichier de documentation
```
---

## Compilation

### Prérequis

- Un compilateur C (ex : `gcc`) installé sur votre machine.

### Compilation manuelle

Ouvrez un terminal dans le dossier du projet et lancez la commande :

```bash
gcc main.c game.c -Wall -o nombre_mystere

```
- Cela va générer un exécutable nommé nombre_mystere (nombre_mystere.exe sous Windows).

## Utilisation du Makefile (optionnel)

- Si vous préférez, vous pouvez utiliser le Makefile fourni pour compiler :

```bash
make
```

- Pour nettoyer les fichiers objets et l’exécutable, utilisez :

```bash
make clean

```

## Utilisation
- Après compilation, lancez le jeu avec la commande :

être dans le dossier src/
```bash
nombre_mystere.exe

```