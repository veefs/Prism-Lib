cmake_minimum_required(VERSION 3.20)
project(PrismLib LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- GLFW -------------------------------------------------------------
# Works identically via:
#   Windows (MSYS2 CLANG64): pacman -S mingw-w64-clang-x86_64-glfw
#   Linux (Debian/Ubuntu):   sudo apt install libglfw3-dev
#   Linux (Arch):            sudo pacman -S glfw
find_package(glfw3 REQUIRED)

# --- GLAD ---------------------------------------------------------------
# GLAD is a generated loader, not a distro package — vendored as source.
# This is the standard approach on every platform, so no divergence here.
add_library(glad STATIC vendor/glad/src/gl.c)
target_include_directories(glad PUBLIC vendor/glad/include)

# --- GLM ------------------------------------------------------------------
# Header-only, fetched once at configure time, fully cross-platform.
include(FetchContent)
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG        1.0.1
)
FetchContent_MakeAvailable(glm)

# --- Main target ----------------------------------------------------------
add_executable(${PROJECT_NAME} src/main.cpp)

target_include_directories(${PROJECT_NAME} PRIVATE include)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        glfw
        glad
        glm::glm
)

if(UNIX AND NOT APPLE)
    target_link_libraries(${PROJECT_NAME} PRIVATE dl)
endif()
