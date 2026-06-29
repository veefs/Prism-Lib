cmake_minimum_required(VERSION 3.20)

project(PrismLib LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ------------------------------------------------------------
# GLFW (system package)
# ------------------------------------------------------------
find_package(glfw3 REQUIRED)

# ------------------------------------------------------------
# GLAD2 (your generated loader)
# ------------------------------------------------------------
add_library(glad STATIC
    vendor/glad/src/gl.c
)

target_include_directories(glad PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor/glad/include
)

# ------------------------------------------------------------
# GLM (header-only dependency)
# ------------------------------------------------------------
include(FetchContent)

FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.1
)

FetchContent_MakeAvailable(glm)

# ------------------------------------------------------------
# Main executable
# ------------------------------------------------------------
add_executable(PrismLib
    src/main.cpp
)

target_include_directories(PrismLib PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(PrismLib PRIVATE
    glfw
    glad
    glm::glm
)

# ------------------------------------------------------------
# Linux system libs (required for GLFW/OpenGL on some distros)
# ------------------------------------------------------------
if(UNIX AND NOT APPLE)
    target_link_libraries(PrismLib PRIVATE dl)
endif()