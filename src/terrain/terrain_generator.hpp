// FILE: terrain_generator.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Generates terrain heightmap.

#pragma once

#include <FastNoiseLite.h>
#include <glm/glm.hpp>

#include "terrain/droplet_erosion.hpp"
#include "terrain/heightmap.hpp"
#include "terrain/terrain_settings.hpp"

namespace terrain {

class TerrainGenerator {
    public:
        Heightmap generate(const TerrainSettings& settings);
        Heightmap generateAgeMap(const TerrainSettings& settings);

    private:
        // meters
        static constexpr float MIN_HEIGHT = 1.0f;
        // static spacing for vegetation age map
        static constexpr float AGE_SPACING = 2.0f;

        Heightmap generateHeightmap(const TerrainSettings& settings);
};

}
