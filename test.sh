#!/bin/sh
set -eu
python3 deck.py
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
for name in cards icons offline; do
  c++ -Isrc -std=c++17 -Wall -Wextra -Werror '-DWORT_DIR="./"' "tests/$name.cpp" -o "$d/$name"
  mkdir "$d/$name-data"
  (cd "$d/$name-data" && "../$name")
done
