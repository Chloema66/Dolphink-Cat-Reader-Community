#!/bin/sh
set -eu
python3 deck.py
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
for name in cards icons; do
  c++ -Isrc -std=c++17 -Wall -Wextra -Werror '-DWORT_DIR="./"' "tests/$name.cpp" -o "$d/$name"
  (cd "$d" && "./$name")
done
