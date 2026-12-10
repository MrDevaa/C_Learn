<#
.SYNOPSIS
    Installe automatiquement le C sous Windows : MSYS2 + GCC + GDB + make.

.DESCRIPTION
    1. Installe MSYS2 avec winget (dans C:\msys64) s'il n'est pas deja la
    2. Met a jour MSYS2 et installe gcc, gdb et make (environnement UCRT64)
    3. Ajoute les dossiers au PATH de l'utilisateur
    4. Verifie que tout fonctionne

    Duree : 5 a 15 minutes selon la connexion.

.EXAMPLE
    Dans PowerShell, a la racine du projet :
    powershell -ExecutionPolicy Bypass -File .\scripts\installer-windows.ps1
#>

$ErrorActionPreference = "Stop"
$Msys = "C:\msys64"
$Bash = Join-Path $Msys "usr\bin\bash.exe"
$DossiersPath = @("$Msys\ucrt64\bin", "$Msys\usr\bin")

function Write-Etape([string]$Texte) {
    Write-Host ""
    Write-Host "==> $Texte" -ForegroundColor Cyan
}

# --- 1. MSYS2 -----------------------------------------------------------------
Write-Etape "1/4 Installation de MSYS2"
if (Test-Path $Bash) {
    Write-Host "MSYS2 est deja installe dans $Msys."
} else {
    if (-not (Get-Command winget -ErrorAction SilentlyContinue)) {
        Write-Host "winget est introuvable. Installez 'App Installer' depuis le Microsoft Store," -ForegroundColor Red
        Write-Host "ou telechargez MSYS2 sur https://www.msys2.org puis relancez ce script." -ForegroundColor Red
        exit 1
    }
    winget install --id MSYS2.MSYS2 --exact --accept-source-agreements --accept-package-agreements
    if (-not (Test-Path $Bash)) {
        Write-Host "MSYS2 n'a pas ete trouve dans $Msys apres l'installation." -ForegroundColor Red
        Write-Host "S'il a ete installe ailleurs, modifiez la variable `$Msys en haut du script." -ForegroundColor Red
        exit 1
    }
}

# --- 2. Paquets ---------------------------------------------------------------
Write-Etape "2/4 Mise a jour de MSYS2 et installation de gcc, gdb, make"
# La premiere mise a jour peut redemarrer le coeur de MSYS2 : on la lance deux fois.
& $Bash -lc "pacman -Syu --noconfirm"
& $Bash -lc "pacman -Syu --noconfirm"
& $Bash -lc "pacman -S --needed --noconfirm mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gdb make"
if ($LASTEXITCODE -ne 0) {
    Write-Host "L'installation des paquets a echoue. Relancez le script." -ForegroundColor Red
    exit 1
}

# --- 3. PATH ------------------------------------------------------------------
Write-Etape "3/4 Ajout au PATH utilisateur"
$PathUtilisateur = [Environment]::GetEnvironmentVariable("Path", "User")
if ($null -eq $PathUtilisateur) { $PathUtilisateur = "" }
$Elements = $PathUtilisateur.Split(";") | Where-Object { $_ -ne "" }

foreach ($dossier in $DossiersPath) {
    if ($Elements -contains $dossier) {
        Write-Host "Deja present : $dossier"
    } else {
        $Elements += $dossier
        Write-Host "Ajoute      : $dossier"
    }
}
[Environment]::SetEnvironmentVariable("Path", ($Elements -join ";"), "User")
# Pour que la verification fonctionne tout de suite dans cette fenetre :
$env:Path = ($DossiersPath -join ";") + ";" + $env:Path

# --- 4. Verification ----------------------------------------------------------
Write-Etape "4/4 Verification"
$ok = $true
foreach ($outil in @("gcc", "gdb", "make")) {
    $cmd = Get-Command $outil -ErrorAction SilentlyContinue
    if ($cmd) {
        $version = (& $outil --version | Select-Object -First 1)
        Write-Host ("  [OK] {0,-5} {1}" -f $outil, $version) -ForegroundColor Green
    } else {
        Write-Host "  [!!] $outil introuvable" -ForegroundColor Red
        $ok = $false
    }
}

if (-not $ok) { exit 1 }

Write-Host ""
Write-Host "Installation terminee !" -ForegroundColor Green
Write-Host "IMPORTANT : fermez puis rouvrez VS Code et tous les terminaux."
Write-Host "Ensuite, a la racine du projet :  make test   puis   make run-nombre_mystere"
