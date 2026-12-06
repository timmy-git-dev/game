
$ErrorActionPreference = "Stop"

# Set project directories.
$PATH_PWD = $PWD.Path
$PATH_INC = Join-Path $PATH_PWD "inc"
$PATH_SRC = Join-Path $PATH_PWD "src"
$PATH_BIN = Join-Path $PATH_PWD "bin"
$PATH_OBJ = Join-Path $PATH_BIN "obj"
$PATH_EXE = Join-Path $PATH_BIN "game.exe"

# Set compiler and SDL2 directories.
$Compiler = "C:\Program Files\LLVM\bin\clang++.exe"
$SDL_DIR = "C:\Libraries\SDL2"
$SDL_INC = Join-Path $SDL_DIR "include\SDL2"
$SDL_LIB = Join-Path $SDL_DIR "lib\x64"
$SDL_DLL = Join-Path $SDL_DIR "lib\x64\SDL2.dll"

# Set compile types.
$FLAGS_BOTH = @("-std=c++23", "-g", "-O0", "-D_REENTRANT")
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
        - -I$SDL_INC
        - -Wall
        - -Wextra
        - -Wpedantic
        - -D_REENTRANT
"@ | Set-Content (Join-Path $PATH_PWD ".clangd")

# Compile source files.
$Sources = Get-ChildItem $PATH_SRC -Recurse -Filter "*.cc" -File

foreach ($Source in $Sources) {
    $Relative = $Source.FullName.Substring($PATH_SRC.Length)
    $Relative = $Relative.TrimStart('\', '/')
    $Object = Join-Path $PATH_OBJ ([IO.Path]::ChangeExtension($Relative, ".obj"))

    Write-Host "Compiling $Relative..."

    New-Item -ItemType Directory -Path (Split-Path $Object -Parent) -Force | Out-Null

    & $Compiler @FLAGS_BOTH @FLAGS_COMP "-I$PATH_INC" "-I$SDL_INC" -c $Source.FullName -o $Object

    if ($LASTEXITCODE -ne 0) {
        throw "Compilation failed: $Relative"
    }
}

# Link project.
Write-Host "Linking project..."

$Objects = Get-ChildItem $PATH_OBJ -Recurse -Filter "*.obj" -File |
    ForEach-Object { $_.FullName }

& $Compiler @FLAGS_BOTH @FLAGS_LINK @Objects `
    "-L$SDL_LIB" -lSDL2main -lSDL2 -o $PATH_EXE

if ($LASTEXITCODE -ne 0) {
    throw "Linking failed"
}

# Copy SDL2 runtime.
Copy-Item $SDL_DLL $PATH_BIN -Force

# Run executable.
Write-Host "-----"
& $PATH_EXE
$RESULT = $LASTEXITCODE
Write-Host "-----"
Write-Host $RESULT

exit $RESULT
