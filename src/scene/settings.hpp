// FILE: settings.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Configurable options.

#pragma once

#include <glm/glm.hpp>

#include "terrain/terrain_settings.hpp"
#include "vegetation/vegetation_settings.hpp"
#include "water/water_settings.hpp"

namespace scene {

struct SunSettings {
    // degrees
    float azimuth = 45.0f;
    float elevation = 30.0f;
    glm::vec3 color = glm::vec3(1.0f);
    float ambient = 0.15f;
    // meters around camera
    float shadowDistance = 350.0f;
};

struct SceneSettings {
    SunSettings sun;
    terrain::TerrainSettings terrain;
    vegetation::VegetationSettings vegetation;
    water::WaterSettings water;
    bool wireframe = false;
};

}
