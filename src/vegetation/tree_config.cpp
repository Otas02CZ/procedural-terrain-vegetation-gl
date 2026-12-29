// FILE: tree_config.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Static tree config definitions to generate.

#include "tree_config.hpp"

namespace vegetation {

// bark layer, twig layer, twig width and length
// layers must match the texture order in vegetation.cpp
static const TreeSkin BEECH = {0, 3, glm::vec2(0.55f, 1.3f)};
static const TreeSkin BROADLEAF = {1, 4, glm::vec2(0.9f, 1.1f)};
static const TreeSkin FIR = {2, 5, glm::vec2(1.15f, 1.3f)};

const std::vector<TreeConfig> TREE_CONFIGS = {
    // wide, round crown
    {
        .type = TreeType::DECIDUOUS, .skin = BEECH, .envelope = Envelope::OVAL,
        .trunkHeight = 2.7f, .crownRadius = 5.2f, .crownHeight = 9.8f,
        .attractionPoints = 900, .influenceRadius = 9.0f, .killDistance = 0.55f,
        .segmentLength = 0.4f, .growthBias = glm::vec3(0.2f, -0.1f, 0.2f),
        .tipRadius = 0.018f, .radiusExponent = 2.1f, .maxTwigRadius = 0.028f
    },
    // wide, flat bottom of the crown
    {
        .type = TreeType::DECIDUOUS, .skin = BROADLEAF, .envelope = Envelope::PARABOLOID_CAP,
        .trunkHeight = 3.0f, .crownRadius = 5.2f, .crownHeight = 9.8f,
        .attractionPoints = 900, .influenceRadius = 9.0f, .killDistance = 0.55f,
        .segmentLength = 0.4f, .growthBias = glm::vec3(0.2f, -0.1f, -0.2f),
        .tipRadius = 0.018f, .radiusExponent = 2.1f, .maxTwigRadius = 0.028f
    },
    // tall, narrow
    {
        .type = TreeType::DECIDUOUS, .skin = BEECH, .envelope = Envelope::OVAL,
        .trunkHeight = 3.6f, .crownRadius = 4.2f, .crownHeight = 14.0f,
        .attractionPoints = 950, .influenceRadius = 7.0f, .killDistance = 0.55f,
        .segmentLength = 0.4f, .growthBias = glm::vec3(-0.1f, 0.2f, -0.1f),
        .tipRadius = 0.018f, .radiusExponent = 2.1f, .maxTwigRadius = 0.028f
    },
    // tall, column
    {
        .type = TreeType::DECIDUOUS, .skin = BROADLEAF, .envelope = Envelope::CYLINDER,
        .trunkHeight = 2.7f, .crownRadius = 3.9f, .crownHeight = 12.0f,
        .attractionPoints = 900, .influenceRadius = 7.5f, .killDistance = 0.55f,
        .segmentLength = 0.4f, .growthBias = glm::vec3(-0.2f, 0.1f, 0.2f),
        .tipRadius = 0.018f, .radiusExponent = 2.1f, .maxTwigRadius = 0.028f
    },
    // small
    {
        .type = TreeType::DECIDUOUS, .skin = BROADLEAF, .envelope = Envelope::OVAL,
        .trunkHeight = 2.0f, .crownRadius = 3.0f, .crownHeight = 6.0f,
        .attractionPoints = 450, .influenceRadius = 12.0f, .killDistance = 0.5f,
        .segmentLength = 0.35f, .growthBias = glm::vec3(-0.2f, 0.2f, -0.2f),
        .tipRadius = 0.016f, .radiusExponent = 2.1f, .maxTwigRadius = 0.025f
    },
    // tall, hanging branches
    {
        .type = TreeType::CONIFER, .skin = FIR, .envelope = Envelope::CONIFER_LAYERS,
        .trunkHeight = 3.2f, .crownRadius = 4.5f, .crownHeight = 18.0f,
        .attractionPoints = 1300, .influenceRadius = 1.8f, .killDistance = 0.4f,
        .segmentLength = 0.35f, .growthBias = glm::vec3(0.1f, 0.0f, -0.1f),
        .tipRadius = 0.014f, .radiusExponent = 2.1f, .maxTwigRadius = 0.023f,
        .layers = 14, .layerSlope = 0.45f
    },
    // small, hanging branches
    {
        .type = TreeType::CONIFER, .skin = FIR, .envelope = Envelope::CONIFER_LAYERS,
        .trunkHeight = 2.4f, .crownRadius = 3.0f, .crownHeight = 12.0f,
        .attractionPoints = 750, .influenceRadius = 1.8f, .killDistance = 0.4f,
        .segmentLength = 0.35f, .growthBias = glm::vec3(-0.1f, 0.0f, 0.1f),
        .tipRadius = 0.014f, .radiusExponent = 2.1f, .maxTwigRadius = 0.023f,
        .layers = 11, .layerSlope = 0.45f
    },
    // tall, rising branches
    {
        .type = TreeType::CONIFER, .skin = FIR, .envelope = Envelope::CONIFER_LAYERS,
        .trunkHeight = 1.5f, .crownRadius = 4.0f, .crownHeight = 17.0f,
        .attractionPoints = 1200, .influenceRadius = 1.8f, .killDistance = 0.4f,
        .segmentLength = 0.35f, .growthBias = glm::vec3(0.1f, 0.1f, 0.1f),
        .tipRadius = 0.014f, .radiusExponent = 2.1f, .maxTwigRadius = 0.023f,
        .layers = 14, .layerSlope = -0.3f
    }
};

}
