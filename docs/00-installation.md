# 🛠️ Installer un environnement C (2026)

Pour programmer en C il faut :
1. un **compilateur** (transforme le code `.c` en programme exécutable) : **GCC** ou **Clang** ;
2. un **éditeur de code** : **VS Code** (gratuit, recommandé ici) ;
3. (conseillé) **make** pour compiler en une commande, et **gdb** pour déboguer.

## ⚡ Installation automatique (recommandée)

Le projet contient un script qui fait toutes les étapes ci-dessous pour vous.

**Windows** : dans PowerShell, à la racine du projet :
```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\installer-windows.ps1
```

**macOS / Linux / WSL** :
```bash
sh scripts/installer-linux-macos.sh
```

Ensuite, fermez et rouvrez le terminal et VS Code, puis passez directement à
[Vérifier l'installation](#-vérifier-que-tout-fonctionne) et à [Configurer VS Code](#-configurer-vs-code).

> `-ExecutionPolicy Bypass` autorise ce script-là uniquement, juste pour cette exécution.
> Par sécurité, Windows bloque par défaut les scripts téléchargés : c'est normal.
> Vous pouvez lire le script avant de le lancer, il est commenté.

---

## 🖐️ Installation manuelle, pas à pas

Choisissez votre système :
- [Windows](#-windows) (recommandé : MSYS2)
- [macOS](#-macos)
- [Linux](#-linux)
- [Vérifier l'installation](#-vérifier-que-tout-fonctionne)
- [Configurer VS Code](#-configurer-vs-code)

---

## 🪟 Windows

### Option A — MSYS2 (recommandée)

MSYS2 fournit un GCC récent (15.x en 2026), `make`, `gdb` et un gestionnaire de paquets.

> ⚠️ N'utilisez plus l'ancien **MinGW** (`C:\MinGW`, mingw.org) : il est abandonné
> depuis des années, son GCC est très vieux et gère mal `%zu`, l'UTF-8, etc.

**1. Installer MSYS2**

Dans PowerShell :
```powershell
winget install --id MSYS2.MSYS2
```
(ou téléchargez l'installeur sur <https://www.msys2.org> et gardez le dossier par défaut `C:\msys64`.)

**2. Installer GCC, make et gdb**

Ouvrez le terminal **« MSYS2 UCRT64 »** depuis le menu Démarrer, puis :
```bash
pacman -Syu          # mise à jour (le terminal peut se fermer : rouvrez-le et relancez)
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gdb make
```

> Pourquoi **UCRT64** ? C'est l'environnement recommandé par MSYS2 : il utilise
> la bibliothèque C moderne de Windows (UCRT), compatible avec les normes récentes.

**3. Ajouter GCC au PATH** (pour l'utiliser depuis PowerShell et VS Code)

PowerShell :
```powershell
[Environment]::SetEnvironmentVariable("Path",
  [Environment]::GetEnvironmentVariable("Path", "User") + ";C:\msys64\ucrt64\bin;C:\msys64\usr\bin",
  "User")
```
Fermez puis rouvrez **tous** les terminaux et VS Code.

> Autre méthode : *Paramètres → Système → Informations système → Paramètres système
> avancés → Variables d'environnement → Path → Modifier → Nouveau*, et ajoutez
> `C:\msys64\ucrt64\bin` puis `C:\msys64\usr\bin`.

### Option B — WSL (Linux dans Windows)

Idéal si vous voulez aussi `valgrind` et les *sanitizers* (outils de détection de bugs
mémoire, indisponibles avec MinGW).
```powershell
wsl --install -d Ubuntu
```
Redémarrez, ouvrez « Ubuntu », puis suivez la section [Linux](#-linux).
Dans VS Code, installez l'extension **WSL** pour ouvrir le projet directement dans Ubuntu.

### Option C — Visual Studio (MSVC)

Le compilateur de Microsoft (`cl.exe`) fonctionne aussi, mais les commandes et options
sont différentes (`/W4` au lieu de `-Wall`…). Ce cours utilise GCC/Clang.

---

## 🍎 macOS

Dans le Terminal :
```bash
xcode-select --install
```
Cela installe **Clang**, `make` et `lldb` (débogueur). La commande `gcc` existe aussi
mais c'est en réalité Clang : tout le cours fonctionne tel quel.

Pour le vrai GCC (optionnel) : `brew install gcc` (puis utilisez `gcc-15`).

---

## 🐧 Linux

**Debian / Ubuntu / Mint :**
```bash
sudo apt update
sudo apt install build-essential gdb valgrind clang clang-format
```

**Fedora :**
```bash
sudo dnf install gcc make gdb valgrind clang clang-tools-extra
```

**Arch :**
```bash
sudo pacman -S base-devel gdb valgrind clang
```

---

## ✅ Vérifier que tout fonctionne

```bash
gcc --version     # doit afficher une version (idéalement >= 13)
make --version
gdb --version
```

Puis, à la racine de ce dépôt :
```bash
make              # compile tout dans build/
make test         # lance les tests
make run-morpion  # lance un jeu
```

Sans `make` (PowerShell, Windows) :
```powershell
.\scripts\build.ps1            # compile tout
.\scripts\build.ps1 -Run morpion
```

Le test le plus simple :
```bash
gcc cours/01-bases/01_hello.c -o hello
./hello            # Windows PowerShell : .\hello.exe
```

---

## 🧩 Configurer VS Code

1. Installez VS Code : <https://code.visualstudio.com> (ou `winget install Microsoft.VisualStudioCode`).
2. Installez l'extension **C/C++** (Microsoft, `ms-vscode.cpptools`).
   Alternative plus moderne et rapide : **clangd** (`llvm-vs-code-extensions.vscode-clangd`).
3. Ouvrez le **dossier** du projet (*Fichier → Ouvrir le dossier*), pas un fichier seul.
4. Ouvrez le terminal intégré (*Terminal → Nouveau terminal*) et compilez avec `make`
   ou `gcc` comme indiqué dans le README.
5. Pour exécuter ou déboguer un fichier seul : ouvrez-le, puis cliquez sur le bouton ▷
   en haut à droite (*Run / Debug C/C++ File*) et choisissez **gcc**. Points d'arrêt : **F9**.

Extensions utiles en plus : **Error Lens** (affiche les erreurs dans le code),
**EditorConfig**, **Code Spell Checker** + dictionnaire français.

---

## 🌐 Sans rien installer (pour tester)

- <https://godbolt.org> (Compiler Explorer) : voir le code assembleur généré.
- <https://www.onlinegdb.com> : compiler et exécuter en ligne.

Pratique pour tester une idée, mais installez un vrai environnement pour apprendre.
