#!/usr/bin/env bash
# Standalone C++ checks for Linux and macOS. Smoke.cpp requires Win64.
set -euo pipefail
cd "$(dirname "$0")/.."
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
mkdir "$work/Builds"
for source in Tests/*.cpp; do
    [[ "$source" == Tests/Smoke.cpp ]] && continue
    name=$(basename "$source" .cpp)
    "${CXX:-c++}" -std=c++17 -O2 -Wall -Wextra "$source" -o "$work/$name"
    (cd "$work" && "./$name")
    echo "$name OK"
done
