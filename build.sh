#!/usr/bin/env bash
# Skrip compile proyek AMR (C++17). Pemakaian: ./build.sh  lalu  ./out/main
set -e
mkdir -p out
g++ -std=c++17 -Wall -Wextra -pedantic -O2 src/*.cpp test/Main.cpp -o out/main
echo "Berhasil: ./out/main"
