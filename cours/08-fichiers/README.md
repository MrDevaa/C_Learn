# Niveau 8 — Les fichiers

| Fichier | Contenu |
|---|---|
| `01_ecrire_lire.c` | `fopen`, modes `r/w/a`, `fprintf`, `fgets` + `sscanf`, `fclose`, `perror` |
| `02_fichier_binaire.c` | `fwrite` / `fread` de structures |

**Règles :** toujours vérifier `fopen` (renvoie `NULL` si échec), toujours `fclose`,
préférer `fgets` + `sscanf` à `fscanf`.

**Mini-projet du niveau :** `projets/carnet_contacts` (sauvegarde en CSV).
