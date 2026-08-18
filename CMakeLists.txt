cmake_minimum_required(VERSION 3.21)
project(robotmath CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # only honoured by the Ninja/Makefile generators

set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/dep/imgui)
set(SDL_DIR ${CMAKE_CURRENT_SOURCE_DIR}/dep/SDL)

if(NOT EXISTS ${IMGUI_DIR}/imgui.h)
  message(FATAL_ERROR "imgui missing. run: git clone --depth 1 --branch v1.92.9b https://github.com/ocornut/imgui.git dep/imgui")
endif()
if(NOT EXISTS ${SDL_DIR}/CMakeLists.txt)
  message(FATAL_ERROR "SDL missing. run: git clone --depth 1 --branch release-3.4.14 https://github.com/libsdl-org/SDL.git dep/SDL")
endif()

# --- SDL3 -------------------------------------------------------------------
# static, so the exe does not need SDL3.dll sitting next to it
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SDL_INSTALL OFF CACHE BOOL "" FORCE)
add_subdirectory(${SDL_DIR} EXCLUDE_FROM_ALL)

# --- imgui core + the sdl3/opengl3 backends ---------------------------------
add_library(imgui STATIC
  ${IMGUI_DIR}/imgui.cpp
  ${IMGUI_DIR}/imgui_draw.cpp
  ${IMGUI_DIR}/imgui_tables.cpp
  ${IMGUI_DIR}/imgui_widgets.cpp
  ${IMGUI_DIR}/imgui_demo.cpp
  ${IMGUI_DIR}/backends/imgui_impl_sdl3.cpp
  ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui PUBLIC ${IMGUI_DIR} ${IMGUI_DIR}/backends)
target_link_libraries(imgui PUBLIC SDL3::SDL3-static opengl32)

# --- the app ----------------------------------------------------------------
add_executable(pid src/pid.cpp)
target_link_libraries(pid PRIVATE imgui)

add_executable(gui src/main.cpp)
target_link_libraries(gui PRIVATE imgui)

# gui subsystem so no console tags along, but keep main() as the entry point
if(MSVC)
  set_target_properties(gui PROPERTIES WIN32_EXECUTABLE TRUE)
  target_link_options(gui PRIVATE /ENTRY:mainCRTStartup)
endif()

# --- clangd -----------------------------------------------------------------
# The Visual Studio generator cannot emit compile_commands.json, so hand clangd
# the same include paths used above. Regenerated on every configure.
file(WRITE ${CMAKE_CURRENT_SOURCE_DIR}/compile_flags.txt
"-xc++
-std=c++17
-I${IMGUI_DIR}
-I${IMGUI_DIR}/backends
-I${SDL_DIR}/include
")
