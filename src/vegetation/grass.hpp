// FILE: grass.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Grass vegetation, setup, placement, buffers, rendering.

#pragma once

#include <cstddef>
#include <vector>

#include <glad/gl.h>
#include <glm/glm.hpp>

#include "rendering/shader.hpp"
#include "rendering/texture_array.hpp"
#include "terrain/terrain.hpp"
#include "vegetation/placement.hpp"
#include "vegetation/vegetation_settings.hpp"

namespace vegetation {

class Grass {
    public: 
        Grass(const VegetationSettings& settings, const terrain::Terrain& terrain, const terrain::TerrainSettings& terrainSettings);
        ~Grass();
        Grass(const Grass&) = delete;
        Grass& operator=(const Grass&) = delete;

        // place grass into world
        void place(const VegetationSettings& settings, const terrain::Terrain& terrain, const terrain::TerrainSettings& terrainSettings);
        // shader must be active
        void draw(const rendering::Shader& shader, const glm::vec3& cameraPosition, const VegetationSettings& settings) const;

    private:
        static constexpr float REGION_SIZE = 32.0f;
        // two planes, cross
        static constexpr int VERTEX_COUNT = 12;

        // square sub-area of the terrain, grass stored together
        struct Region {
            // bounding box
            glm::vec3 low;
            glm::vec3 high;
            int firstInstance;
            int instanceCount;
        };

        rendering::TextureArray texture;
        std::vector<Region> regions;

        GLuint vao = 0;
        GLuint instanceBuffer = 0;
};
    
}
