# 📇 Carnet de contacts

Le **projet de synthèse** : on ajoute, recherche et supprime des contacts, et tout
est sauvegardé dans le fichier `contacts.csv`.

## Notions de C utilisées
| Notion | Où ? |
|---|---|
| Structures imbriquées | `Contact` dans `Carnet` |
| **Tableau dynamique** (`malloc`/`realloc`/`free`) | `carnet_ajouter()`, `carnet_liberer()` |
| Pattern sûr pour `realloc` | variable temporaire `nouveau` |
| `memmove` / `memcpy` | suppression, copie de champs |
| Fichiers : `fopen`, `fprintf`, `fgets`, `fclose`, `perror` | sauvegarde / chargement |
| `size_t` et `%zu` | tailles et indices |
| Bloc `{ }` dans un `case` | pour déclarer des variables locales |

## Compiler et lancer
```bash
make run-carnet_contacts
```

## Vérifier qu'il n'y a pas de fuite mémoire
Sous Linux / macOS / WSL :
```bash
make clean && make SANITIZE=1 projets
./build/projets/carnet_contacts
# ou bien :
valgrind --leak-check=full ./build/projets/carnet_contacts
```

## Pour aller plus loin
- Trier les contacts par nom avec `qsort()`.
- Modifier un contact existant.
- Gérer correctement un `;` dans un champ (guillemets, comme le vrai format CSV).
