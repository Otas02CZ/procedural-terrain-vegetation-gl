// FILE: tree_placement.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Places trees, based on terrain height, slope, age and density.

#include "tree_placement.hpp"

namespace vegetation {

// 0 to 1, same as in terrain.frag
static float ramp(float low, float high, float value) {
    return glm::smoothstep(low, glm::max(high, low + 0.001f), value);
}

std::vector<PlacedTree> TreePlacement::place(const terrain::Heightmap& heightmap, const terrain::Heightmap& ageMap,
    const terrain::TerrainSettings& terrainSettings, const VegetationSettings& settings, int modelsPerConfig) {
    std::vector<PlacedTree> trees;
    std::mt19937 random(terrainSettings.seed);
    std::uniform_real_distribution<float> random01(0.0f, 1.0f);

    // makes clearings and thinner parts in forests
    FastNoiseLite densityNoise(terrainSettings.seed + 4);
    densityNoise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    densityNoise.SetFrequency(settings.densityFrequency);

    // indices of configs by type
    std::vector<int> deciduous;
    std::vector<int> conifers;
    for (int i = 0; i < static_cast<int>(TREE_CONFIGS.size()); i++) {
        (TREE_CONFIGS[i].type == TreeType::CONIFER ? conifers : deciduous).push_back(i);
    }

    const terrain::MaterialSettings& material = terrainSettings.material;
    float halfSize = heightmap.getWorldSize() * 0.5f;
    int cells = static_cast<int>(heightmap.getWorldSize() / CELL_SIZE);

    for (int cellZ = 0; cellZ < cells; cellZ++) {
        for (int cellX = 0; cellX < cells; cellX++) {
            // random position in the middle of the cell, keeps distance from neighbors
            float x = (cellX + glm::mix(0.15f, 0.85f, random01(random))) * CELL_SIZE - halfSize;
            float z = (cellZ + glm::mix(0.15f, 0.85f, random01(random))) * CELL_SIZE - halfSize;

            // age map dictates where trees can grow
            float age = ageMap.sample(x, z);
            float forest = ramp(material.ageLow, material.ageHigh, age);
            float density = ramp(-0.6f, 0.4f, densityNoise.GetNoise(x, z));
            float chance = glm::max(forest * density * settings.density, MIN_CHANCE);
            if (random01(random) > chance || slopeAt(heightmap, x, z) > settings.maxSlope) {
                continue;
            }

            // more conifers with height, then any tree of that type
            float height = heightmap.sample(x, z);
            bool isConifer = random01(random) < ramp(settings.coniferLow, settings.coniferHigh, height);
            const std::vector<int>& configs = isConifer ? conifers : deciduous;
            int config = configs[random() % configs.size()];
            int variant = random() % modelsPerConfig;

            // older forests have larger trees, each is slightly different
            float scale = glm::mix(0.65f, 1.0f, age) * glm::mix(0.8f, 1.2f, random01(random));
            float rotation = random01(random) * glm::two_pi<float>();
            trees.push_back({{glm::vec3(x, height - SINK, z), scale, rotation}, config * modelsPerConfig + variant});
        }
    }

    return trees;
}

float TreePlacement::slopeAt(const terrain::Heightmap& heightmap, float x, float z) const {
    // height change per meter, from points 1 m to each side
    glm::vec2 slope(
        heightmap.sample(x + 1.0f, z) - heightmap.sample(x - 1.0f, z),
        heightmap.sample(x, z + 1.0f) - heightmap.sample(x, z - 1.0f));
    return glm::degrees(glm::atan(glm::length(slope) * 0.5f));
}

}
