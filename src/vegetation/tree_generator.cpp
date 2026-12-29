// FILE: tree_generator.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Generates tree skeletons with space colonization algorithm.
//       http://dx.doi.org/10.2312/NPH/NPH07/063-070
//       Ported and simplified version from:
//       https://github.com/Otas02CZ/pcg-voxel-land-demo/blob/master/Scripts/TreeGenerator.cs

#include "tree_generator.hpp"

namespace vegetation {

TreeGenerator::TreeGenerator(const TreeConfig& config, int seed)
    : config(config), random(seed) {
}

std::vector<TreeNode> TreeGenerator::generate() {
    createPoints();
    createTrunk();
    grow();
    computeRadii();
    return nodes;
}

float TreeGenerator::random01() {
    return std::uniform_real_distribution<float>(0.0f, 1.0f)(random);
}

float TreeGenerator::envelopeRadius(float height) const {
    switch (config.envelope) {
        case Envelope::OVAL:
            return glm::sqrt(1.0f - (2.0f * height - 1.0f) * (2.0f * height - 1.0f));
        case Envelope::PARABOLOID_CAP:
            return glm::sqrt(1.0f - height);
        case Envelope::CONIFER_LAYERS:
            // same radius within a layer
            return 1.0f - glm::floor(height * config.layers) / config.layers;
        default:
            return 1.0f;
    }
}

void TreeGenerator::createPoints() {
    while (static_cast<int>(points.size()) < config.attractionPoints) {
        // random point in a box, keep only inside of the envelope
        float x = random01() * 2.0f - 1.0f;
        float z = random01() * 2.0f - 1.0f;
        float height = random01();
        float radius = glm::sqrt(x * x + z * z);
        float maxRadius = envelopeRadius(height);

        if (radius >= maxRadius) {
            continue;
        }

        if (config.envelope == Envelope::CONIFER_LAYERS) {
            // thin sloped layers
            height = (glm::floor(height * config.layers) + 0.15f * random01()) / config.layers;
        }
        else if (random01() > glm::mix(INTERIOR, 1.0f, radius / maxRadius)) {
            continue;
        }

        glm::vec3 position(x * config.crownRadius, config.trunkHeight + height * config.crownHeight, z * config.crownRadius);
        position.y -= config.layerSlope * radius * config.crownRadius;
        position.y = glm::max(position.y, 0.3f);
        points.push_back({position, 0, INFINITY});
    }
}

void TreeGenerator::createTrunk() {
    // conifers have trunk up to the top
    float height = config.trunkHeight;
    if (config.type == TreeType::CONIFER) {
        height += config.crownHeight;
    }

    nodes.push_back({glm::vec3(0.0f), -1, 0.0f});
    while (nodes.back().position.y < height) {
        glm::vec3 step(random01() - 0.5f, 0.0f, random01() - 0.5f);
        step = 0.12f * config.segmentLength * step;
        step.y = config.segmentLength;
        int parent = static_cast<int>(nodes.size()) - 1;
        nodes.push_back({nodes.back().position + step, parent, 0.0f});
    }
}

void TreeGenerator::grow() {
    std::vector<glm::vec3> lastGrowth;
    int checkedNodes = 0;

    for (int iteration = 0; iteration < MAX_ITERATIONS && !points.empty(); iteration++) {
        int nodeCount = static_cast<int>(nodes.size());
        lastGrowth.resize(nodeCount, glm::vec3(0.0f));

        // nearest node of each point, only new nodes can be closer
        for (AttractionPoint& point : points) {
            for (int i = checkedNodes; i < nodeCount; i++) {
                float distance = glm::distance(point.position, nodes[i].position);
                if (distance < point.distance) {
                    point.distance = distance;
                    point.nearestNode = i;
                }
            }
        }
        checkedNodes = nodeCount;

        // reached points
        std::erase_if(points, [this](const AttractionPoint& point) {
            return point.distance < config.killDistance;
        });

        // points pull their nearest node
        std::vector<glm::vec3> directions(nodeCount, glm::vec3(0.0f));
        for (const AttractionPoint& point : points) {
            if (point.distance <= config.influenceRadius) {
                directions[point.nearestNode] += (point.position - nodes[point.nearestNode].position) / point.distance;
            }
        }

        // add new nodes
        for (int i = 0; i < nodeCount; i++) {
            if (glm::length(directions[i]) < 0.001f) {
                continue;
            }
            glm::vec3 growth = glm::normalize(directions[i]) + config.growthBias;
            // same growth would only repeat the last node
            if (glm::length(growth) < 0.001f || growth == lastGrowth[i]) {
                continue;
            }
            lastGrowth[i] = growth;
            nodes.push_back({nodes[i].position + glm::normalize(growth) * config.segmentLength, i, 0.0f});
        }

        if (static_cast<int>(nodes.size()) == nodeCount) {
            break;
        }
    }
}

void TreeGenerator::computeRadii() {
    // r^n = r1^n + r2^n + ..., from tips to root
    std::vector<float> sums(nodes.size(), 0.0f);
    for (int i = static_cast<int>(nodes.size()) - 1; i >= 0; i--) {
        TreeNode& node = nodes[i];
        node.radius = config.tipRadius;
        if (sums[i] > 0.0f) {
            node.radius = glm::pow(sums[i], 1.0f / config.radiusExponent);
        }
        if (node.parent >= 0) {
            sums[node.parent] += glm::pow(node.radius, config.radiusExponent);
        }
    }
}

}
