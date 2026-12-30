// FILE: lake_generator.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Finds depressions of the terrain and fills them with water.

#pragma once

#include <functional>
#include <queue>
#include <utility>
#include <vector>

#include <glm/glm.hpp>

#include "terrain/heightmap.hpp"
#include "terrain/terrain_settings.hpp"

namespace terrain {

// creates water map of water surface heights for all terrain positions
// lakes are areas of connected samples with height higher than terrain
class LakeGenerator {
    public:
        Heightmap generate(const Heightmap& heightmap, const LakeSettings& settings);

    private:
        // part of the depth removed in one step from a too large lake
        static constexpr float LOWER_STEP = 0.1f;

        // priority flood, fills each depression up to its lowest exit
        Heightmap fill(const Heightmap& heightmap);
        // iteratively lowers water level of overly large lakes
        void limitSize(Heightmap& waterMap, const Heightmap& heightmap, const LakeSettings& settings);
        // indices of all samples of the lake that contains the start sample
        std::vector<int> collectLake(const Heightmap& waterMap, const Heightmap& heightmap, int start, std::vector<bool>& visited);
};

}
