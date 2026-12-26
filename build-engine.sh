set -eu
set -- miami
d=$1
cmake -S "$d" -B "$d-u1" -GNinja -DCMAKE_TOOLCHAIN_FILE="$PWD/cross.cmake" -DLIBRW_PLATFORM=GL3 -DLIBRW_GL3_GFXLIB=GLFW -Dglfw3_DIR="$PWD/shim" -DCMAKE_BUILD_TYPE=Release -DOPENGL_gl_LIBRARY="$PWD/sysroot/usr/lib/aarch64-linux-gnu/libGLESv2.so" -DOPENGL_INCLUDE_DIR="$PWD/sysroot/usr/include" -DCMAKE_EXE_LINKER_FLAGS="-fuse-ld=lld -Wl,--allow-shlib-undefined"
nice -n 10 ninja -C "$d-u1" -j3

mkdir -p runtime/bin runtime/engine
aarch64-linux-gnu-gcc -O2 -DENGINE=\"reVC\" launch.c -o runtime/bin/game
cp miami-u1/src/reVC runtime/engine/
