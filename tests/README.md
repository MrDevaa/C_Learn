# 🧪 Tests unitaires

Un **test unitaire** est un petit programme qui appelle une fonction avec des
valeurs connues et vérifie qu'elle renvoie le bon résultat.

```bash
make test
```

Pourquoi c'est une bonne pratique ?
- On détecte immédiatement si une modification casse quelque chose.
- On est **obligé** de séparer la logique (testable) de l'affichage (`main.c`).
- Les tests servent de documentation : ils montrent comment utiliser les fonctions.

Ici on utilise simplement `assert()` de `<assert.h>`. Dans de vrais projets on
utilise souvent un petit framework : **Unity**, **CMocka**, **Criterion** ou **µnit**.

> ⚠️ `assert()` est désactivé si on compile avec `-DNDEBUG` (mode release) : ne
> jamais mettre dans un `assert()` du code qui doit **toujours** s'exécuter.
