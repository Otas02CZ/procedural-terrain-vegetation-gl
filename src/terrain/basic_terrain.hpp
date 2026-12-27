// FILE: basic_terrain.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Generates simple noise terrain heightmap and geometry.

#pragma once

#include <vector>
#include <cstdint>
#include <algorithm>
#include <glad/gl.h>
#include <glm/glm.hpp>
#include <FastNoiseLite.h>


struct TerrainVertex {
    glm::vec3 position;
    glm::vec3 normal;
};

class BasicTerrain {
    public:
        BasicTerrain(int width, int depth, float minHeight, float maxHeight, float spacing);
        const std::vector<TerrainVertex>& getVertices() const;
        const std::vector<std::uint32_t>& getIndices() const;

    private:
        int width;
        int depth;
        std::vector<float> heightmap;
        std::vector<TerrainVertex> vertices;
        std::vector<std::uint32_t> indices;

        void setHeight(int x, int z, float value);
        float getHeight(int x, int z) const;
        float getHeightClamp(int x, int z) const;


        void generateHeightmap(float spacing, float minHeight, float maxHeight);

};
