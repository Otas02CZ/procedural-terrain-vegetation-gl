// FILE: water_settings.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Settings of water waves and rendering.

#pragma once

namespace water {

struct WaterSettings {
    float waveHeight = 0.2f; // meters
    float waveLength = 6.0f; // meters
    float waveSpeed = 1.0f; // multiplier
    float detail = 75.0f; // tessellation, same meaning as for terrain
};

}
