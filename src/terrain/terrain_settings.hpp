// FILE: terrain_settings.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Configurable options.

#pragma once

namespace terrain {

struct TerrainSettings {
    int seed = 42;
    float worldSize = 1024.0f; // meters
    float spacing = 1.0f; // meters between height samples
    float maxHeight = 180.0f;

    // tessellation detail
    float detail = 50.0f;
};

}
