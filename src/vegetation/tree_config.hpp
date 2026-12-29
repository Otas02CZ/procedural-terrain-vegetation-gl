// FILE: tree_config.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Tree configurations, types, envelopes, tree skin and general config.

#pragma once

#include <vector>

#include <glm/glm.hpp>

namespace vegetation {

enum class TreeType {
    DECIDUOUS,
    CONIFER
};

// crown shape
enum class Envelope {
    OVAL,
    CYLINDER,
    PARABOLOID_CAP,
    CONIFER_LAYERS
};

// layers in the tree texture array
struct TreeSkin {
    int barkLayer;
    int twigLayer;
    glm::vec2 twigSize; // meters
};

// in meters
struct TreeConfig {
    TreeType type;
    TreeSkin skin;

    Envelope envelope;
    float trunkHeight; // below the crown
    float crownRadius;
    float crownHeight;

    // space colonization
    int attractionPoints;
    float influenceRadius;
    float killDistance;
    float segmentLength;
    glm::vec3 growthBias;

    // branches
    float tipRadius;
    float radiusExponent;
    float maxTwigRadius; // thinner branches have twigs

    // only for CONIFER_LAYERS
    int layers = 0;
    // positive hangs down, negative rises
    float layerSlope = 0.0f;
};

// static tree configurations
extern const std::vector<TreeConfig> TREE_CONFIGS;

}
