
cmake_minimum_required(VERSION 3.20)

project(ProceduralTerrain VERSION 0.1 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(LIBS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/libs")
set(SRC_DIR  "${CMAKE_CURRENT_SOURCE_DIR}/src")

# ------------------------------------------------------------
# SDL3 - build from submodule (static library)
# ------------------------------------------------------------
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_DISABLE_INSTALL ON CACHE BOOL "" FORCE)

add_subdirectory("${LIBS_DIR}/SDL" EXCLUDE_FROM_ALL)

# ------------------------------------------------------------
# GLAD 2 - OpenGL function loader
# ------------------------------------------------------------
add_library(glad STATIC
    "${LIBS_DIR}/glad/src/gl.c"
)

target_include_directories(glad PUBLIC
    "${LIBS_DIR}/glad/include"
)

# ------------------------------------------------------------
# Dear ImGui - SDL3 + OpenGL backends
# ------------------------------------------------------------
set(IMGUI_DIR "${LIBS_DIR}/imgui")

add_library(imgui STATIC
    "${IMGUI_DIR}/imgui.cpp"
    "${IMGUI_DIR}/imgui_draw.cpp"
    "${IMGUI_DIR}/imgui_tables.cpp"
    "${IMGUI_DIR}/imgui_widgets.cpp"
    "${IMGUI_DIR}/imgui_demo.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_sdl3.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp"
)

target_include_directories(imgui PUBLIC
    "${IMGUI_DIR}"
    "${IMGUI_DIR}/backends"
)

target_link_libraries(imgui PUBLIC SDL3::SDL3)

# ------------------------------------------------------------
# Header-only libraries
# ------------------------------------------------------------

# GLM
add_library(glm_headers INTERFACE)
target_include_directories(glm_headers INTERFACE
    "${LIBS_DIR}/glm"
)

# STB
add_library(stb_headers INTERFACE)
target_include_directories(stb_headers INTERFACE
    "${LIBS_DIR}/stb"
)

# FastNoiseLite
add_library(fastnoise_lite INTERFACE)
target_include_directories(fastnoise_lite INTERFACE
    "${LIBS_DIR}/FastNoiseLite/Cpp"
)

# ------------------------------------------------------------
# Application sources (including subdirectories)
# ------------------------------------------------------------
file(GLOB_RECURSE APP_SOURCES CONFIGURE_DEPENDS
    "${SRC_DIR}/*.cpp"
    "${SRC_DIR}/*.c"
)

add_executable(${PROJECT_NAME} ${APP_SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
    "${SRC_DIR}"
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    SDL3::SDL3
    glad
    imgui
    glm_headers
    stb_headers
    fastnoise_lite
)

# ------------------------------------------------------------
# Resources
# ------------------------------------------------------------
target_compile_definitions(${PROJECT_NAME} PRIVATE
    "RESOURCE_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}/res\""
)

# ------------------------------------------------------------
# Compiler warnings
# ------------------------------------------------------------
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE
        -Wall -Wextra -Wpedantic
    )
endif()
