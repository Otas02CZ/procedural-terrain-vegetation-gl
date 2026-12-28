// FILE: droplet_erosion.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Hydraulic erosion of heightmap, simulates single water droplets.

#pragma once

#include <random>
#include <vector>
#include <glm/glm.hpp>

#include "terrain/heightmap.hpp"
#include "terrain/terrain_settings.hpp"

namespace terrain {

class DropletErosion {
    public:
        void erode(Heightmap& heightmap, const ErosionSettings& settings, int seed);

    private:
        // samples from the border where erosion fades in
        static constexpr float BORDER_FADE = 16.0f;

        struct Surface {
            float height;
            glm::vec2 gradient;
        };

        struct BrushSample {
            int x;
            int z;
            float weight;
        };

        std::vector<BrushSample> createBrush(int radius);
        Surface sampleSurface(const Heightmap& heightmap, glm::vec2 position);
        void simulateDroplet(Heightmap& heightmap, const ErosionSettings& settings, const std::vector<BrushSample>& brush, glm::vec2 position);
        void deposit(Heightmap& heightmap, glm::vec2 position, float amount);
        float erodeBrush(Heightmap& heightmap, const std::vector<BrushSample>& brush, glm::vec2 position, float amount);
};

}
