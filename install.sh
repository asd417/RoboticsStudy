#!/bin/sh
# clones the deps CMakeLists.txt expects in dep/
set -e
cd "$(dirname "$0")"

[ -d dep/imgui ] || git clone --depth 1 --branch v1.92.9b https://github.com/ocornut/imgui.git dep/imgui
[ -d dep/SDL ]   || git clone --depth 1 --branch release-3.4.14 https://github.com/libsdl-org/SDL.git dep/SDL

echo "deps ready. now: cmake -B build && cmake --build build"
