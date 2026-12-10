#!/usr/bin/env sh
# =============================================================================
#  Installe automatiquement le C sous Linux ou macOS : compilateur, make, débogueur.
#
#  Utilisation (à la racine du projet) :
#      sh scripts/installer-linux-macos.sh
#
#  Le script demande votre mot de passe (sudo) pour installer les paquets.
#  Sous Windows avec WSL : lancez-le dans le terminal Ubuntu.
# =============================================================================
set -e

etape() {
    printf '\n==> %s\n' "$1"
}

etape "Detection du systeme"
SYSTEME=$(uname -s)

if [ "$SYSTEME" = "Darwin" ]; then
    echo "macOS detecte."
    etape "Installation des outils de developpement Apple (clang, make, lldb)"
    if xcode-select -p >/dev/null 2>&1; then
        echo "Deja installes."
    else
        xcode-select --install
        echo "Une fenetre s'est ouverte : cliquez sur 'Installer', attendez la fin,"
        echo "puis relancez ce script pour la verification."
        exit 0
    fi

elif [ -f /etc/debian_version ]; then
    echo "Debian / Ubuntu / Mint detecte."
    etape "Installation des paquets"
    sudo apt-get update
    sudo apt-get install -y build-essential gdb valgrind clang clang-format

elif command -v dnf >/dev/null 2>&1; then
    echo "Fedora detecte."
    etape "Installation des paquets"
    sudo dnf install -y gcc make gdb valgrind clang clang-tools-extra

elif command -v pacman >/dev/null 2>&1; then
    echo "Arch / Manjaro detecte."
    etape "Installation des paquets"
    sudo pacman -S --needed --noconfirm base-devel gdb valgrind clang

elif command -v zypper >/dev/null 2>&1; then
    echo "openSUSE detecte."
    etape "Installation des paquets"
    sudo zypper install -y gcc make gdb valgrind clang

else
    echo "Systeme non reconnu : installez gcc, make et gdb avec votre gestionnaire de paquets."
    exit 1
fi

etape "Verification"
ERREUR=0
for outil in gcc make; do
    if command -v "$outil" >/dev/null 2>&1; then
        printf '  [OK] %-5s %s\n' "$outil" "$("$outil" --version | head -n 1)"
    else
        printf '  [!!] %s introuvable\n' "$outil"
        ERREUR=1
    fi
done
if command -v gdb >/dev/null 2>&1; then
    printf '  [OK] %-5s %s\n' gdb "$(gdb --version | head -n 1)"
elif command -v lldb >/dev/null 2>&1; then
    printf '  [OK] %-5s %s\n' lldb "$(lldb --version | head -n 1)"
fi

if [ "$ERREUR" -ne 0 ]; then
    exit 1
fi

printf '\nInstallation terminee !\n'
echo "A la racine du projet :  make test   puis   make run-nombre_mystere"
