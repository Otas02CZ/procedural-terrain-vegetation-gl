// FILE: placement.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Places trees and grass, based on terrain height, slope, age, water and density.

#include "placement.hpp"

namespace vegetation {

// 0 to 1, same as in terrain.frag
static float ramp(float low, float high, float value) {
    return glm::smoothstep(low, glm::max(high, low + 0.001f), value);
}

// slope vector to degrees
static float degrees(const glm::vec2& slope) {
    return glm::degrees(glm::atan(glm::length(slope)));
}

// water map is above the terrain only in lakes
static bool isUnderWater(const terrain::Heightmap& heightmap, const terrain::Heightmap& waterMap, float x, float z) {
    return waterMap.sample(x, z) > heightmap.sample(x, z);
}

// density noise for density of tree and grass placement
static FastNoiseLite setupDensityNoise(const terrain::TerrainSettings& terrainSettings, const VegetationSettings& settings) {
    FastNoiseLite densityNoise(terrainSettings.seed + 4);
    densityNoise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    densityNoise.SetFrequency(settings.densityFrequency);
    return densityNoise;
}

std::vector<PlacedTree> Placement::placeTrees(const terrain::Heightmap& heightmap, const terrain::Heightmap& ageMap,
    const terrain::Heightmap& waterMap, const terrain::TerrainSettings& terrainSettings, const VegetationSettings& settings, int modelsPerConfig) {
    std::vector<PlacedTree> trees;
    std::mt19937 random(terrainSettings.seed);
    std::uniform_real_distribution<float> random01(0.0f, 1.0f);

    // makes clearings and thinner parts in forests
    FastNoiseLite densityNoise = setupDensityNoise(terrainSettings, settings);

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
            if (random01(random) > chance || degrees(slopeAt(heightmap, x, z)) > settings.maxSlope) {
                continue;
            }

            if (isUnderWater(heightmap, waterMap, x, z)) {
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

std::vector<GrassInstance> Placement::placeGrass(const terrain::Heightmap& heightmap, const terrain::Heightmap& ageMap,
    const terrain::Heightmap& waterMap, const terrain::TerrainSettings& terrainSettings, const VegetationSettings& settings,
    glm::vec2 start, float size, int seed) {
    
    std::vector<GrassInstance> grass;
    std::mt19937 random(seed);
    std::uniform_real_distribution<float> random01(0.0f, 1.0f);

    // density grass placement
    FastNoiseLite densityNoise = setupDensityNoise(terrainSettings, settings);

    const terrain::MaterialSettings& material = terrainSettings.material;
    int cells = static_cast<int>(size / GRASS_CELL_SIZE);
    for (int cellZ = 0; cellZ < cells; cellZ++) {
        for (int cellX = 0; cellX < cells; cellX++) {
            // random position offset within the cell
            float x = start.x + (cellX + random01(random)) * GRASS_CELL_SIZE;
            float z = start.y + (cellZ + random01(random)) * GRASS_CELL_SIZE;

            // opposite of trees, less grass in old forests
            float meadow = 1.0f - ramp(material.ageLow, material.ageHigh, ageMap.sample(x, z));
            float density = ramp(-0.6f, 0.4f, densityNoise.GetNoise(x, z));
            if (random01(random) > meadow * density * settings.grassDensity) {
                continue;
            }
            if (isUnderWater(heightmap, waterMap, x, z)) {
                continue;
            }
            // rock starts here
            glm::vec2 slope = slopeAt(heightmap, x, z);
            if (degrees(slope) > material.slopeLow) {
                continue;
            }

            float scale = glm::mix(0.7f, 1.3f, random01(random));
            float rotation = random01(random) * glm::two_pi<float>();
            grass.push_back({glm::vec3(x, heightmap.sample(x, z) - GRASS_SINK, z), slope, scale, rotation});
        }
    }

    return grass;
}

glm::vec2 Placement::slopeAt(const terrain::Heightmap& heightmap, float x, float z) const {
    // height change per meter, from points 1 m to each side
    return 0.5f * glm::vec2(
        heightmap.sample(x + 1.0f, z) - heightmap.sample(x - 1.0f, z),
        heightmap.sample(x, z + 1.0f) - heightmap.sample(x, z - 1.0f));
}

}
