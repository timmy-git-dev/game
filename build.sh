set -e

if [[ "$1" == "lin" ]]; then
    TARGET="x86_64-pc-linux-gnu"
elif [[ "$1" == "win" ]]; then
    TARGET="x86_64-w64-windows-gnu"
else
    echo "No target specified!"
    exit
fi

# Set project directories.
PATH_PWD="$PWD"
PATH_INC="$PATH_PWD/inc"
PATH_SRC="$PATH_PWD/src"
PATH_BIN="$PATH_PWD/bin"
PATH_OBJ="$PATH_BIN/obj"
PATH_EXE="$PATH_BIN/game.exe"

# Set compile types.
COMPILE_VERSION="-std=c++23"
FLAGS_BOTH="-g3 -O0 -D_REENTRANT"
FLAGS_COMP="-I/usr/include/SDL2"
FLAGS_LINK="-lSDL2"

# Re-create the object directory & delete the old executable.
rm -rf $PATH_OBJ
mkdir -p $PATH_OBJ

# Create the .clangd file to ensure IDE-syntax works correctly.
cat <<EOF > ${PATH_PWD}/.clangd
CompileFlags:
    Add:
        - -std=c++23
        - -I$PATH_INC
        - -Wall
        - -Wextra
        - -Wpedantic
        - -static
        - -I/usr/include/SDL2
        - -IC:\msys64\clang64\include\SDL2\SDL.h
        - -D_REENTRANT
        - -lSDL2
EOF

# Gather all .cc files and compile each one into it's corresponding bin/obj/ location.
PATHS_CC=$(find "$PATH_SRC" -type f -name "*.cc")
for PATH_SRC_CC in $PATHS_CC; do
    PATH_REL_CC="${PATH_SRC_CC#$PATH_SRC}"
    PATH_OBJ_O="$PATH_OBJ${PATH_REL_CC%.cc}.o"
    PATH_SUB_OBJ="${PATH_OBJ_O%/*}"

    echo "  Compiling $PATH_REL_CC..."

    mkdir -p "$PATH_SUB_OBJ"

    clang++ --target="$TARGET" $COMPILE_VERSION $FLAGS_BOTH $FLAGS_COMP -I$PATH_INC -c "$PATH_SRC_CC" -o "$PATH_OBJ_O"
done

echo "Linking project..."

# Gather all compiled object files and link the project.
PATHS_O=$(find "$PATH_OBJ" -type f -name "*.o")
clang++ --target="$TARGET" $COMPILE_VERSION  $FLAGS_BOTH $FLAGS_LINK $PATHS_O -o $PATH_EXE

set +e
echo "-----"
"$PATH_EXE"
RESULT=$?
echo "-----"

echo "$RESULT"
exit $RESULT