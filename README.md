# Procedural Generator and Visualizer of Terrains with Vegetation in OpenGL and C++

This application generates and visualizes configurable landscapes of dynamic terrain with lakes, trees and grass.

## Features

- Terrain
  - Base combination of fractal and ridged noise
  - Eroded with droplet erosion
  - Textured with both planar and triplanar projection
  - Rendered with tessellation
  - 3 different textures
- Lakes
  - Extracted with Priority Flood algorithm
  - Rendered with tessellation
  - Noise-based waves, fresnel, ...
- Trees
  - Tree skeletons created with Space Colonization algorithm
  - Generation of tubular tree meshes
  - Twigs positioned around small skeleton nodes
  - 4 levels of detail
  - Rendering with mesh instancing
  - Textures for 3 types of bark and twigs
- Grass
  - Tufts of basic 2 cross positioned planes
  - Single grass texture
  - Precomputed positions
  - Rendered with instancing around camera
- Other
  - Basic sky, Rayleigh and Mie scattering, sun disc
  - Basic density fog
  - Shadows via Shadow Mapping
  - Configuration options

## Building and Running

### Used libraries

- FastNoiseLite
- GLAD
- GLM
- Dear Imgui
- SDL
- STB

### Requirements

- Git, CMake 3.20 or newer and Ninja
- Compiler with C++20 support
- Graphics card and driver with OpenGL 4.6 support
- Linux only: development packages needed by SDL, see [SDL docs](https://github.com/libsdl-org/SDL/blob/main/docs/README-linux.md)

SDL, Dear ImGui and FastNoiseLite are included as git submodules. Other libraries are part of the repository.

### Getting the source code

Clone the repository together with submodules:

```
git clone --recurse-submodules https://github.com/Otas02CZ/procedural-terrain-vegetation-gl.git
cd procedural-terrain-vegetation-gl
```

If it was cloned without them, or after pulling changes that update them, initialize the submodules with:

```
git submodule update --init --recursive
```

### Release build

For release build use:

```
cmake -S . -B build/Release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/Release -j
```

The executable is created at `build/Release/ProceduralTerrain`.

### Debug build

For debug build use:

```
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j
```

The executable is created at `build/ProceduralTerrain`.

#### Notes

Shaders and textures from the `res/` folder included in the final build.

## AI Disclosure

This project was developed with the help of AI LLM models. Namely Claude Code (Opus 5.6) was utilized and guided to implement large portion of the application code.
