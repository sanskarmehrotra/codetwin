#!/usr/bin/env bash
# Build CodeTwin and run every unit test.
# Usage (Git Bash / Linux / macOS, from the repo root):   ./build.sh
set -e
FLAGS="-std=c++17 -O2 -Wall"

echo "Building codetwin..."
g++ $FLAGS src/main.cpp -o codetwin

mkdir -p build
total_fail=0
for t in tests/test_*.cpp; do
    name=$(basename "$t" .cpp)
    g++ $FLAGS "$t" -o "build/$name"
    printf "%-16s " "$name"
    if ! "./build/$name" | tail -n 1; then total_fail=1; fi
done

if [ $total_fail -ne 0 ]; then echo "SOME TESTS FAILED"; exit 1; fi
echo "All tests passed. Try:  ./codetwin data/examples"
