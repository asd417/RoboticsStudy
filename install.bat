@echo off
REM clones the deps CMakeLists.txt expects in dep/
cd /d "%~dp0"

if not exist dep\imgui (
  git clone --depth 1 --branch v1.92.9b https://github.com/ocornut/imgui.git dep/imgui
  if errorlevel 1 exit /b 1
)
if not exist dep\SDL (
  git clone --depth 1 --branch release-3.4.14 https://github.com/libsdl-org/SDL.git dep/SDL
  if errorlevel 1 exit /b 1
)

echo deps ready. now: cmake -B build ^&^& cmake --build build
