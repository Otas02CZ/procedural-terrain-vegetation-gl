// FILE: water.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Water surface of lakes, tiles, textures, rendering.

#pragma once

#include <cstddef>
#include <set>
#include <utility>
#include <vector>

#include <FastNoiseLite.h>
#include <glad/gl.h>
#include <glm/glm.hpp>

#include "rendering/shader.hpp"
#include "terrain/terrain.hpp"
#include "water/water_settings.hpp"

namespace water {

// Lakes are covered by square tiles, each one is a tessellated patch at the water level of its lake.
// Tiles reach out of the lake, the exact shape is cut out in the fragment shader by the depth texture.
class Water {
    public:
        Water(const terrain::Terrain& terrain);
        ~Water();
        Water(const Water&) = delete;
        Water& operator=(const Water&) = delete;

        // new tiles and depth, needed after each change of terrain or lakes
        void generate(const terrain::Terrain& terrain);
        // shader must be active
        // transparent, everything visible through the water has to be drawn before
        void draw(const rendering::Shader& shader, const WaterSettings& settings) const;

    private:
        // meters
        static constexpr float TILE_SIZE = 16.0f;
        // pixels along one side of the wave texture
        static constexpr int WAVE_RESOLUTION = 512;
        // number of noise waves along one side of the wave texture
        // same as size of the first layer in waterWaves() in common.glsl
        static constexpr float WAVES_PER_SIDE = 8.0f;

        // sent to the vertex shader as is
        struct Tile {
            glm::vec2 corner; // x and z with the lowest values, meters, world space
            float level; // height of the water surface
        };

        float worldSize = 0.0f;
        int tileCount = 0;

        GLuint vao = 0;
        GLuint tileBuffer = 0;
        GLuint depthTexture = 0; // water depth in meters, 0 is dry
        GLuint waveTexture = 0; // repeating noise, r is height, gb its slope

        void uploadTiles(const std::vector<Tile>& tiles);
        void uploadDepth(const std::vector<float>& depth, int resolution);
        // does not depend on terrain, created only once
        void createWaveTexture();
};

}
