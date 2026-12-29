// FILE: heightmap.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Terrain heightmap, square of height values.

#include "heightmap.hpp"

namespace terrain {

Heightmap::Heightmap(float worldSize, float spacing) {
    this->worldSize = worldSize;
    this->spacing = spacing;

    resolution = static_cast<int>(worldSize / spacing) + 1;
    data.resize(resolution * resolution);
}

float Heightmap::getHeight(int x, int z) const {
    return data[z * resolution + x];
}

void Heightmap::setHeight(int x, int z, float value) {
    data[z * resolution + x] = value;
}

float Heightmap::sample(float x, float z) const {
    // position in the grid, world center 0, 0
    float gridX = glm::clamp((x + worldSize * 0.5f) / spacing, 0.0f, resolution - 1.0f);
    float gridZ = glm::clamp((z + worldSize * 0.5f) / spacing, 0.0f, resolution - 1.0f);

    // first of the four samples around, the last one has no next neighbor
    int cellX = glm::min(static_cast<int>(gridX), resolution - 2);
    int cellZ = glm::min(static_cast<int>(gridZ), resolution - 2);

    // along x on both sides, then between them
    float back = glm::mix(getHeight(cellX, cellZ), getHeight(cellX + 1, cellZ), gridX - cellX);
    float front = glm::mix(getHeight(cellX, cellZ + 1), getHeight(cellX + 1, cellZ + 1), gridX - cellX);
    return glm::mix(back, front, gridZ - cellZ);
}

int Heightmap::getResolution() const {
    return resolution;
}

float Heightmap::getWorldSize() const {
    return worldSize;
}

float Heightmap::getSpacing() const {
    return spacing;
}

const std::vector<float>& Heightmap::getData() const {
    return data;
}

}
