// FILE: terrain.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Terrain, owns heightmap, its texture rep and draws it with tessellation.

#pragma once

#include <glad/gl.h>

#include "rendering/shader.hpp"
#include "rendering/texture_array.hpp"
#include "terrain/heightmap.hpp"
#include "terrain/lake_generator.hpp"
#include "terrain/terrain_settings.hpp"
#include "terrain/terrain_generator.hpp"

namespace terrain {

class Terrain {
    public:
        Terrain(const TerrainSettings& settings);
        ~Terrain();
        Terrain(const Terrain&) = delete;
        Terrain& operator=(const Terrain&) = delete;

        void regenerate(const TerrainSettings& settings);
        // only lakes, heightmap stays the same
        void regenerateLakes(const LakeSettings& settings);
        // shader must be active
        void draw(const rendering::Shader& shader, const TerrainSettings& settings) const;

        const Heightmap& getHeightmap() const;
        const Heightmap& getAgeMap() const;
        // height of the water surface, same as heightmap where it is dry
        const Heightmap& getWaterMap() const;

    private:
        // height samples per patch side
        static constexpr int PATCH_SIZE = 32;

        Heightmap heightmap;
        Heightmap ageMap;
        Heightmap waterMap;
        rendering::TextureArray albedoMaps;
        rendering::TextureArray normalMaps;

        GLuint heightTexture = 0;
        GLuint ageTexture = 0;
        GLuint vao = 0;

        void uploadMap(const Heightmap& map, GLuint& mapTexture);
};

}
