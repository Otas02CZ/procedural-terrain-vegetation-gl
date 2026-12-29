// FILE: tree_generator.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Generates tree skeletons with space colonization algorithm.
//       http://dx.doi.org/10.2312/NPH/NPH07/063-070
//       Ported and simplified version from:
//       https://github.com/Otas02CZ/pcg-voxel-land-demo/blob/master/Scripts/TreeGenerator.cs

#pragma once

#include <cmath>
#include <random>
#include <vector>

#include <glm/glm.hpp>

#include "vegetation/tree_config.hpp"

namespace vegetation {

struct TreeNode {
    glm::vec3 position;
    int parent; // -1 for root, always before its children
    float radius;
};

// single use, one instance generates one tree
class TreeGenerator {
    public:
        TreeGenerator(const TreeConfig& config, int seed);

        std::vector<TreeNode> generate();

    private:
        static constexpr int MAX_ITERATIONS = 400;
        // share of points kept in the middle
        // most branches lead to crown surface
        static constexpr float INTERIOR = 0.15f;

        struct AttractionPoint {
            glm::vec3 position;
            int nearestNode;
            float distance;
        };

        const TreeConfig& config;
        std::mt19937 random;
        std::vector<AttractionPoint> points;
        std::vector<TreeNode> nodes;

        // 0 to 1
        float random01();
        // of the crown, both relative 0 to 1
        float envelopeRadius(float height) const;
        void createPoints();
        void createTrunk();
        void grow();
        void computeRadii();
};

}
