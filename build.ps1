$ErrorActionPreference = "Stop"


$PATH_PWD = $PWD.Path
$PATH_INC = "$PATH_PWD\inc"
$PATH_SRC = "$PATH_PWD\src"
$PATH_LIB = "$PATH_PWD\lib"
$PATH_BIN = "$PATH_PWD\bin"
$PATH_OBJ = "$PATH_BIN\obj"
$PATH_EXE = "$PATH_BIN\game.exe"

$COMPILER = "g++"
$SDL_DIR = "C:\Libraries\SDL2-2.32.10"
$SDL_INC = "$SDL_DIR\x86_64-w64-mingw32\include"
$SDL_LIB = "$SDL_DIR\x86_64-w64-mingw32\lib"
$SDL_DLL = "$PATH_LIB\SDL2.dll"

$FLAGS_BOTH = @("-std=c++23", "-Wall", "-Wextra", "-Wpedantic")
$FLAGS_COMP = @("-I$PATH_INC", "-I$SDL_INC")
$FLAGS_LINK = @("-L$SDL_LIB", "-lmingw32", "-lSDL2main", "-lSDL2", "-lopengl32")


if (Test-Path $PATH_BIN) {
    Remove-Item $PATH_BIN -Recurse -Force
}
New-Item -ItemType Directory -Path $PATH_OBJ -Force | Out-Null


@"
CompileFlags:
    Add:
        - -std=c++23
        - -I$PATH_INC
        - -I$SDL_INC
        - -Wall
        - -Wextra
        - -Wpedantic
"@ | Set-Content (Join-Path "$PATH_PWD\.clangd")


Write-Host "Compiling..."
$Sources = Get-ChildItem $PATH_SRC -Recurse -File | Where-Object { $_.Extension -in @(".cc", ".cpp", ".c") }
$Objects = @()

foreach ($Source in $Sources) {
    $Relative = $Source.FullName.Substring($PATH_SRC.Length).TrimStart('\', '/')
    $Object = Join-Path $PATH_OBJ ([IO.Path]::ChangeExtension($Relative, ".o"))

    New-Item -ItemType Directory -Path (Split-Path $Object -Parent) -Force | Out-Null

    & $Compiler @FLAGS_BOTH @FLAGS_COMP -c $Source.FullName -o $Object

    $Objects += $Object
}


Write-Host "Linking..."
& $Compiler @FLAGS_BOTH @Objects @FLAGS_LINK -o $PATH_EXE

Copy-Item $SDL_DLL $PATH_BIN -Force


Write-Host "Running..."
& $PATH_EXE