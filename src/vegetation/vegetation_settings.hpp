// FILE: vegetation_settings.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Settings of trees and grass models, their placement and rendering.

#pragma once

namespace vegetation {

struct VegetationSettings {
    // models
    int seed = 1;
    int modelsPerConfig = 3; // different trees generated from each config

    // placement
    float density = 0.8f; // chance of a tree in a dense forest, 0 to 1
    float densityFrequency = 0.01f;
    float maxSlope = 38.0f; // degrees
    // terrain height in meters
    // conifers start to appear, only conifers
    float coniferLow = 35.0f;
    float coniferHigh = 90.0f;

    // rendering, multiplies distances of all levels of detail
    float lodDistance = 1.0f;

    // grass settings
    float grassDensity = 0.8f; // chance of grass 0 to 1
    float grassDistance = 80.0f; // meters rendering only
};

}
