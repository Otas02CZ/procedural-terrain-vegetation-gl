// FILE: terrain_settings.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Configurable options.

#pragma once

namespace terrain {

struct NoiseSettings {
    float baseFrequency = 0.0012f;
    float hillFrequency = 0.0042f;
    float ridgeFrequency = 0.0024f;

    // base noise values where mountains start and are full
    float maskLow = 0.375f;
    float maskHigh = 0.95f;

    // sum should be 1 to stay within max height
    float baseWeight = 0.38f;
    float hillWeight = 0.12f;
    float ridgeWeight = 0.50f;
};

struct ErosionSettings {
    bool enabled = true;
    float dropletsPerPosition = 0.625f;
    int maxSteps = 64; // path length
    int radius = 2; // samples, size of brush, channels
    float inertia = 0.1f; // ignores bumps
    float capacity = 1.0f; // amount of transported soil
    float minSlope = 0.02f; // more erosion on flat ground
    float erosionRate = 0.3f; // speed of soil collection
    float depositionRate = 0.3f; // speed of soil deposition
    float evaporation = 0.02f; // water slowly evaporates, shorter paths
    float gravity = 4.0f; // faster drops
};

struct TerrainSettings {
    int seed = 42;
    float worldSize = 512.0f; // meters
    float spacing = 0.5f; // meters between height samples
    float maxHeight = 300.0f;
    NoiseSettings noise;
    ErosionSettings erosion;

    float ageFrequency = 0.006f; // vegetation placement age, texture blending

    // tessellation detail
    float detail = 75.0f;
};

}
