// FILE: terrain_generator.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Generates terrain heightmap.

#include "terrain_generator.hpp"

namespace terrain {

Heightmap TerrainGenerator::generate(const TerrainSettings& settings) {
    // todo erosion
    return generateNoise(settings);
}

Heightmap TerrainGenerator::generateNoise(const TerrainSettings& settings) {
    FastNoiseLite noise;
    noise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    noise.SetSeed(settings.seed);
    noise.SetFrequency(0.0075f);
    noise.SetFractalOctaves(5);
    noise.SetFractalType(FastNoiseLite::FractalType_FBm);

    Heightmap heightmap(settings.worldSize, settings.spacing);
    int resolution = heightmap.getResolution();
    float halfSize = settings.worldSize * 0.5f;

    for (int z = 0; z < resolution; z++) {
        for (int x = 0; x < resolution; x++) {
            // sample in meters from the center
            // spacing and size do not change the landscape
            float worldX = x * settings.spacing - halfSize;
            float worldZ = z * settings.spacing - halfSize;

            float noiseValue = noise.GetNoise(worldX, worldZ);
            noiseValue = (noiseValue + 1.0f) * 0.5f;
            heightmap.setHeight(x, z, MIN_HEIGHT + noiseValue * (settings.maxHeight - MIN_HEIGHT));
        }
    }

    return heightmap;
}

}
