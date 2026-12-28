// FILE: terrain_generator.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Generates terrain heightmap and vegetation age map.

#include "terrain_generator.hpp"

namespace terrain {

Heightmap TerrainGenerator::generate(const TerrainSettings& settings) {
    Heightmap heightmap = generateHeightmap(settings);
    if (settings.erosion.enabled) {
        DropletErosion().erode(heightmap, settings.erosion, settings.seed);
    }
    return heightmap;
}

Heightmap TerrainGenerator::generateHeightmap(const TerrainSettings& settings) {
    const NoiseSettings& noise = settings.noise;

    FastNoiseLite baseNoise;
    baseNoise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    baseNoise.SetSeed(settings.seed);
    baseNoise.SetFrequency(noise.baseFrequency);
    baseNoise.SetFractalOctaves(3);
    baseNoise.SetFractalType(FastNoiseLite::FractalType_FBm);

    FastNoiseLite hillNoise;
    hillNoise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    hillNoise.SetSeed(settings.seed + 1);
    hillNoise.SetFrequency(noise.hillFrequency);
    hillNoise.SetFractalOctaves(4);
    hillNoise.SetFractalType(FastNoiseLite::FractalType_FBm);

    FastNoiseLite ridgeNoise;
    ridgeNoise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    ridgeNoise.SetSeed(settings.seed + 2);
    ridgeNoise.SetFrequency(noise.ridgeFrequency);
    ridgeNoise.SetFractalOctaves(4);
    ridgeNoise.SetFractalGain(0.4f);
    ridgeNoise.SetFractalType(FastNoiseLite::FractalType_Ridged);

    Heightmap heightmap(settings.worldSize, settings.spacing);
    int resolution = heightmap.getResolution();
    float halfSize = settings.worldSize * 0.5f;
    // low has to be below high
    float maskHigh = glm::max(noise.maskHigh, noise.maskLow + 0.001f);

    for (int z = 0; z < resolution; z++) {
        for (int x = 0; x < resolution; x++) {
            // sample in meters from the center
            // spacing and size do not change the landscape
            float worldX = x * settings.spacing - halfSize;
            float worldZ = z * settings.spacing - halfSize;

            // noise sampling
            float baseValue = baseNoise.GetNoise(worldX, worldZ);
            baseValue = (baseValue + 1.0f) * 0.5f;
            float hillValue = hillNoise.GetNoise(worldX, worldZ);
            hillValue = (hillValue + 1.0f) * 0.5f;
            float ridgeValue = ridgeNoise.GetNoise(worldX, worldZ);
            ridgeValue = (ridgeValue + 1.0f) * 0.5f;

            float mountainMask = glm::smoothstep(noise.maskLow, maskHigh, baseValue);

            float height =  noise.baseWeight * baseValue * baseValue
                            + noise.hillWeight * hillValue
                            + noise.ridgeWeight * mountainMask * ridgeValue;

            heightmap.setHeight(x, z, MIN_HEIGHT + height * (settings.maxHeight - MIN_HEIGHT));
        }
    }

    return heightmap;
}

// vegetation age map
Heightmap TerrainGenerator::generateAgeMap(const TerrainSettings& settings) {
    FastNoiseLite noise;
    noise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    noise.SetSeed(settings.seed + 3);
    noise.SetFrequency(settings.ageFrequency);
    noise.SetFractalOctaves(3);
    noise.SetFractalType(FastNoiseLite::FractalType_FBm);

    Heightmap age(settings.worldSize, AGE_SPACING);
    int resolution = age.getResolution();
    float halfSize = settings.worldSize * 0.5f;

    for (int z = 0; z < resolution; z++) {
        for (int x = 0; x < resolution; x++) {
            float worldX = x * AGE_SPACING - halfSize;
            float worldZ = z * AGE_SPACING - halfSize;
            float value = noise.GetNoise(worldX, worldZ);
            age.setHeight(x, z, (value + 1.0f) * 0.5f);
        }
    }

    return age;
}

}
