#!/usr/bin/env bash
# Құрастыру және барлық тестілерді іске қосу (Linux / macOS / Git Bash)
set -e
mkdir -p build outputs
g++ -std=c++17 -Wall -Wextra -o build/pointers src/pointers.cpp
g++ -std=c++17 -Wall -Wextra -o build/train src/train.cpp
build/pointers < tests/pointers_input.txt | tee outputs/pointers.txt
for t in 1500 1620 2300 0000 error; do
  echo "=== train, тест: $t ==="
  build/train < tests/train_$t.txt | tee outputs/train_$t.txt
done
