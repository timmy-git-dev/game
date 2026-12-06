
$ErrorActionPreference = "Stop"

# Set project directories.
$PATH_PWD = $PWD.Path
$PATH_INC = Join-Path $PATH_PWD "inc"
$PATH_SRC = Join-Path $PATH_PWD "src"
$PATH_BIN = Join-Path $PATH_PWD "bin"
$PATH_OBJ = Join-Path $PATH_BIN "obj"
$PATH_EXE = Join-Path $PATH_BIN "game.exe"

# Set compiler and SDL2 paths.
$Compiler = "C:\msys64\clang64\bin\clang++.exe"

$SDL_CFLAGS = @(
    "-IC:\msys64\clang64\include\SDL2",
    "-D_REENTRANT"
)

$SDL_LIBS = @(
    "-LC:\msys64\clang64\lib",
    "-lSDL2"
)

# Set compile types.
$COMPILE_VERSION = "-std=c++23"
$FLAGS_BOTH = @("-g3", "-O0")
$FLAGS_COMP = @("-Wall", "-Wextra", "-Wpedantic")
$FLAGS_LINK = @()

# Re-create object directory.
if (Test-Path $PATH_OBJ) {
    Remove-Item $PATH_OBJ -Recurse -Force
}
New-Item -ItemType Directory -Path $PATH_OBJ -Force | Out-Null

# Generate .clangd.
@"
CompileFlags:
    Add:
        - -std=c++23
        - -I$PATH_INC
        - -Wall
        - -Wextra
        - -Wpedantic
        - -D_REENTRANT
        - -IC:/msys64/clang64/include/SDL2
"@ | Set-Content (Join-Path $PATH_PWD ".clangd")

# Gather and compile source files.
$Sources = Get-ChildItem $PATH_SRC -Recurse -Filter "*.cc" -File

foreach ($Source in $Sources) {
    $Relative = $Source.FullName.Substring($PATH_SRC.Length)
    $Relative = $Relative.TrimStart('\', '/')
    $Object = Join-Path $PATH_OBJ ([IO.Path]::ChangeExtension($Relative, ".o"))

    Write-Host "Compiling $Relative..."

    $ObjectDir = Split-Path $Object -Parent
    New-Item -ItemType Directory -Path $ObjectDir -Force | Out-Null

    & $Compiler $COMPILE_VERSION @FLAGS_BOTH @FLAGS_COMP @SDL_CFLAGS "-I$PATH_INC" -c $Source.FullName -o $Object

    if ($LASTEXITCODE -ne 0) {
        throw "Compilation failed: $Relative"
    }
}

Write-Host "Linking project..."

$Objects = Get-ChildItem $PATH_OBJ -Recurse -Filter "*.o" -File |
    ForEach-Object { $_.FullName }

& $Compiler $COMPILE_VERSION @FLAGS_BOTH @FLAGS_LINK @Objects @SDL_LIBS -o $PATH_EXE

if ($LASTEXITCODE -ne 0) {
    throw "Linking failed"
}

Write-Host "-----"

& $PATH_EXE
$RESULT = $LASTEXITCODE

Write-Host "-----"
Write-Host $RESULT

exit $RESULT