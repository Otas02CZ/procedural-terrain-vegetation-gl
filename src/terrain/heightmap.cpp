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
