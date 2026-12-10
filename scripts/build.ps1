<#
.SYNOPSIS
    Compile le projet sous Windows SANS make (equivalent simplifie du Makefile).

.EXAMPLE
    .\scripts\build.ps1                 # compile tout dans build\
    .\scripts\build.ps1 -Run morpion    # compile puis lance un projet
    .\scripts\build.ps1 -Test           # compile et lance les tests
    .\scripts\build.ps1 -Clean          # supprime build\

    Si PowerShell refuse d'executer le script :
    powershell -ExecutionPolicy Bypass -File .\scripts\build.ps1
#>
param(
    [string]$Run,
    [switch]$Test,
    [switch]$Clean,
    [string]$CC = "gcc"
)

$ErrorActionPreference = "Stop"
$Racine = Split-Path -Parent $PSScriptRoot
Set-Location $Racine
$Build = Join-Path $Racine "build"

if ($Clean) {
    if (Test-Path $Build) { Remove-Item -Recurse -Force $Build }
    Write-Host "build\ supprime."
    return
}

if (-not (Get-Command $CC -ErrorAction SilentlyContinue)) {
    Write-Host "ERREUR : '$CC' est introuvable. Voir docs\00-installation.md" -ForegroundColor Red
    exit 1
}

$Flags = @("-std=c17", "-Wall", "-Wextra", "-Wpedantic", "-Wshadow", "-Wformat=2",
           "-Wstrict-prototypes", "-g", "-O0")
$Erreurs = 0

function Invoke-Compilation([string]$Sortie, [string[]]$Sources, [string[]]$Extra = @()) {
    $dossier = Split-Path -Parent $Sortie
    New-Item -ItemType Directory -Force $dossier | Out-Null
    Write-Host "  $Sortie"
    & $CC @Flags @Extra @Sources -o $Sortie -lm
    if ($LASTEXITCODE -ne 0) { $script:Erreurs++ }
}

$Commun = Get-ChildItem "projets\commun\*.c" | ForEach-Object { $_.FullName }

# --- Projets ---
$Projets = Get-ChildItem "projets" -Directory | Where-Object { Test-Path (Join-Path $_.FullName "src") }

if ($Run) {
    $src = Get-ChildItem "projets\$Run\src\*.c" | ForEach-Object { $_.FullName }
    $exe = "build\projets\$Run.exe"
    Invoke-Compilation $exe ($src + $Commun) @("-Iprojets\commun")
    if ($Erreurs -eq 0) { & ".\$exe" }
    return
}

Write-Host "== Projets"
foreach ($p in $Projets) {
    $src = Get-ChildItem (Join-Path $p.FullName "src\*.c") | ForEach-Object { $_.FullName }
    Invoke-Compilation "build\projets\$($p.Name).exe" ($src + $Commun) @("-Iprojets\commun")
}

if ($Test) {
    Write-Host "== Tests"
    $tests = @{
        "test_calcul"                 = @("projets\calculatrice\src\calcul.c")
        "test_morpion"                = @("projets\morpion\src\morpion.c")
        "test_nombre_mystere"         = @("projets\nombre_mystere\src\jeu.c") + $Commun
        "test_pierre_feuille_ciseaux" = @("projets\pierre_feuille_ciseaux\src\regles.c")
    }
    foreach ($t in $tests.Keys) {
        Invoke-Compilation "build\tests\$t.exe" (@("tests\$t.c") + $tests[$t]) @("-Iprojets\commun")
    }
    foreach ($t in $tests.Keys) {
        & ".\build\tests\$t.exe"
        if ($LASTEXITCODE -ne 0) { $Erreurs++ }
    }
} else {
    Write-Host "== Cours"
    foreach ($f in Get-ChildItem "cours\*\*.c") {
        $rel = $f.FullName.Substring($Racine.Length + 1)
        if ($rel -like "cours\09-modules\*" -or $f.Name -eq "05_nouveautes_c23.c") { continue }
        Invoke-Compilation ("build\" + [IO.Path]::ChangeExtension($rel, ".exe")) @($f.FullName)
    }
    $modules = Get-ChildItem "cours\09-modules\*.c" | ForEach-Object { $_.FullName }
    Invoke-Compilation "build\cours\09-modules\programme.exe" $modules

    Write-Host "== Exercices"
    foreach ($f in Get-ChildItem "exercices\solutions\*.c") {
        Invoke-Compilation "build\exercices\solutions\$($f.BaseName).exe" @($f.FullName)
    }
}

if ($Erreurs -gt 0) {
    Write-Host "$Erreurs erreur(s)." -ForegroundColor Red
    exit 1
}
Write-Host "Termine sans erreur." -ForegroundColor Green
