// FILE: placement.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Places trees and grass, based on terrain height, slope, age, water and density.

#pragma once

#include <random>
#include <vector>

#include <FastNoiseLite.h>
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

#include "terrain/heightmap.hpp"
#include "terrain/terrain_settings.hpp"
#include "vegetation/tree_config.hpp"
#include "vegetation/vegetation_settings.hpp"

namespace vegetation {

// one tree on the terrain, sent to the vertex shader as is
struct TreeInstance {
    glm::vec3 position; // meters, world space
    float scale;
    float rotation; // around y axis, radians
};

// grass tuft, sent to the vertex shader as is
// no actual grass mesh, prepared in vertex shader
struct GrassInstance {
    glm::vec3 position; // meters, world space
    glm::vec2 slope; // height change per meter in x and z
    float scale;
    float rotation; // around y axis, radians
};

struct PlacedTree {
    TreeInstance instance;
    int model; // index of the generated tree, config * modelsPerConfig + variant
};

class Placement {
    public:
        // places trees
        // modelsPerConfig is the number of really generated models
        std::vector<PlacedTree> placeTrees(const terrain::Heightmap& heightmap, const terrain::Heightmap& ageMap,
            const terrain::Heightmap& waterMap, const terrain::TerrainSettings& terrainSettings, const VegetationSettings& settings, int modelsPerConfig);
        // places grass in a single sub-region 
        std::vector<GrassInstance> placeGrass(const terrain::Heightmap& heightmap, const terrain::Heightmap& ageMap,
            const terrain::Heightmap& waterMap, const terrain::TerrainSettings& terrainSettings, const VegetationSettings& settings,
            glm::vec2 start, float size, int seed);

    private:
        // terrain is split into square cells, each has one tree at most, meters
        static constexpr float CELL_SIZE = 5.5f;
        // chance of a lone tree outside of forests
        static constexpr float MIN_CHANCE = 0.012f;
        // trees are moved down, hides trunk on slopes, meters
        static constexpr float SINK = 0.2f;
        // cells for grass placement, similar to terrain
        static constexpr float GRASS_CELL_SIZE = 0.5f;
        // grass moves down a bit, as trees
        static constexpr float GRASS_SINK = 0.03f;

        // height change per meter
        glm::vec2 slopeAt(const terrain::Heightmap& heightmap, float x, float z) const;
};

}
