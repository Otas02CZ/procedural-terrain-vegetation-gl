// FILE: tree_mesh.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Tree mesh data and levels of detail.

#pragma once

#include <array>
#include <vector>

#include <glm/glm.hpp>

namespace vegetation {

// single lod config, skeleton simplification
struct TreeLod {
    float distance; // from camera, meters
    int sides; // of trunk tube
    float minRadius; // thinner branches skipped, meters
    int nodeStep; // only every nth skeleton node
    int twigStep; // only every nth twig
};

inline constexpr int LOD_COUNT = 4;

// from the most detailed
inline constexpr std::array<TreeLod, LOD_COUNT> TREE_LODS = {{
    {0.0f, 8, 0.0f, 1, 1},
    {40.0f, 5, 0.03f, 2, 2},
    {100.0f, 4, 0.06f, 3, 5},
    {250.0f, 3, 0.10f, 5, 12}
}};

struct TreeVertex {
    glm::vec3 position; // meters, trunk starts at 0, 0, 0
    glm::vec3 normal;
    glm::vec3 uv; // z, texture array layer
    float brightness; // darker inside the crown
    float translucency; // 1 twigs, 0 bark
};

// branches and twigs together, drawn as GL_TRIANGLES
struct TreeMesh {
    std::vector<TreeVertex> vertices;
    std::vector<unsigned int> indices;
};

}
