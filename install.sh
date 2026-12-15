#!/data/data/com.termux/files/usr/bin/bash
set -Eeuo pipefail
PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
INSTALL_PREFIX="${PREFIX:-/data/data/com.termux/files/usr}"
BUILD_DIR="$PROJECT_DIR/build"
echo "=== MathLang Installer ==="
[[ -f "$PROJECT_DIR/CMakeLists.txt" ]] || { echo "CMakeLists.txt not found."; exit 1; }
for tool in cmake clang clang++ make; do
    command -v "$tool" >/dev/null 2>&1 || { echo "Missing $tool. Install: pkg install cmake clang make boost"; exit 1; }
done
if ! printf '#include <boost/multiprecision/cpp_dec_float.hpp>\n' | clang++ -std=c++20 -x c++ -fsyntax-only - >/dev/null 2>&1; then
    echo "Boost headers missing. Install: pkg install boost"; exit 1
fi
cmake -S "$PROJECT_DIR" -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$INSTALL_PREFIX"
cmake --build "$BUILD_DIR" -j2
cmake --install "$BUILD_DIR"
echo "MathLang installed."
echo "Run: mathlang run /path/to/program.mth"
echo "Compile: mathlang compile /path/to/program.mth -o program.smth"
