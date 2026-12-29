// FILE: tree_placement.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Places trees, based on terrain height, slope, age and density.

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

struct PlacedTree {
    TreeInstance instance;
    int model; // index of the generated tree, config * modelsPerConfig + variant
};

class TreePlacement {
    public:
        // modelsPerConfig is the number of really generated models
        std::vector<PlacedTree> place(const terrain::Heightmap& heightmap, const terrain::Heightmap& ageMap,
            const terrain::TerrainSettings& terrainSettings, const VegetationSettings& settings, int modelsPerConfig);

    private:
        // terrain is split into square cells, each has one tree at most, meters
        static constexpr float CELL_SIZE = 5.5f;
        // chance of a lone tree outside of forests
        static constexpr float MIN_CHANCE = 0.012f;
        // trees are moved down, hides trunk on slopes, meters
        static constexpr float SINK = 0.2f;

        // degrees
        float slopeAt(const terrain::Heightmap& heightmap, float x, float z) const;
};

}
