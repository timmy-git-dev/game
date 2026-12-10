$ErrorActionPreference = "Stop"

# Set project directories.
$PATH_PWD = $PWD.Path
$PATH_INC = Join-Path $PATH_PWD "inc"
$PATH_SRC = Join-Path $PATH_PWD "src"
$PATH_BIN = Join-Path $PATH_PWD "bin"
$PATH_OBJ = Join-Path $PATH_BIN "obj"
$PATH_EXE = Join-Path $PATH_BIN "game.exe"

# Set compile types.
$COMPILE_VERSION = "-std=c++23"
$FLAGS_BOTH = @("-g3", "-O0", "-Wall", "-Wextra", "-Wpedantic")
$FLAGS_COMP = @("-I$PATH_INC", "-IC:\Libraries\SDL2-2.32.10\x86_64-w64-mingw32\include")
$FLAGS_LINK = @(
    "-LC:\Libraries\SDL2-2.32.10\x86_64-w64-mingw32\lib"
    "-lmingw32"
    "-lSDL2main"
    "-lSDL2"
    "-lopengl32"
)

# Re-create the full bin directory.
if (Test-Path $PATH_BIN) {
    Remove-Item $PATH_BIN -Recurse -Force
}
New-Item -ItemType Directory -Path $PATH_OBJ -Force | Out-Null
Copy-Item -Path (Join-Path $PATH_PWD "dat") -Destination $PATH_BIN -Recurse

# Create the .clangd file to ensure IDE-syntax works correctly.
@"
CompileFlags:
    Add:
        - -std=c++23
        - -I$PATH_INC
        - -Wall
        - -Wextra
        - -Wpedantic
        - -IC:\Libraries\SDL2-2.32.10\x86_64-w64-mingw32\include
"@ | Set-Content -Path (Join-Path $PATH_PWD ".clangd") -Encoding UTF8

# Gather all .cc files and compile each one into it's corresponding bin/obj/ location.
$PATHS_CC = Get-ChildItem -Path $PATH_SRC -Recurse -File -Filter "*.cc"

foreach ($PATH_SRC_CC in $PATHS_CC) {
    $PATH_REL_CC = $PATH_SRC_CC.FullName.Substring($PATH_SRC.Length).TrimStart([char[]]@('\', '/'))
    $PATH_OBJ_O = Join-Path $PATH_OBJ ([IO.Path]::ChangeExtension($PATH_REL_CC, ".o"))
    $PATH_SUB_OBJ = Split-Path $PATH_OBJ_O -Parent

    Write-Host "  Compiling $PATH_REL_CC..."

    New-Item -ItemType Directory -Path $PATH_SUB_OBJ -Force | Out-Null

    & g++ $COMPILE_VERSION @FLAGS_BOTH @FLAGS_COMP -c $PATH_SRC_CC.FullName -o $PATH_OBJ_O

    if ($LASTEXITCODE -ne 0) {
        throw "Compilation failed: $PATH_REL_CC"
    }
}

$PATHS_C = Get-ChildItem -Path $PATH_SRC -Recurse -File -Filter "*.c"

foreach ($PATH_SRC_C in $PATHS_C) {
    $PATH_REL_C = $PATH_SRC_C.FullName.Substring($PATH_SRC.Length).TrimStart([char[]]@('\', '/'))
    $PATH_OBJ_O = Join-Path $PATH_OBJ ([IO.Path]::ChangeExtension($PATH_REL_C, ".o"))
    $PATH_SUB_OBJ = Split-Path $PATH_OBJ_O -Parent

    Write-Host "  Compiling $PATH_REL_C..."

    New-Item -ItemType Directory -Path $PATH_SUB_OBJ -Force | Out-Null

    & g++ $COMPILE_VERSION @FLAGS_BOTH @FLAGS_COMP -c $PATH_SRC_C.FullName -o $PATH_OBJ_O

    if ($LASTEXITCODE -ne 0) {
        throw "Compilation failed: $PATH_REL_C"
    }
}

Write-Host "Linking project..."

# Gather all compiled object files and link the project.
$PATHS_O = Get-ChildItem -Path $PATH_OBJ -Recurse -File -Filter "*.o" |
    ForEach-Object { $_.FullName }

& g++ $COMPILE_VERSION @FLAGS_BOTH @PATHS_O @FLAGS_LINK -o $PATH_EXE

if ($LASTEXITCODE -ne 0) {
    throw "Linking failed."
}

Set-Location $PATH_BIN

Write-Host "-----"
& $PATH_EXE
$RESULT = $LASTEXITCODE
Write-Host "-----"

Write-Host "$RESULT"
exit $RESULT