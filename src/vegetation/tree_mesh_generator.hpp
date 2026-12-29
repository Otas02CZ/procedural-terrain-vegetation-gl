// FILE: tree_mesh_generator.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Generates tree meshes from a tree skeleton.
//       Branches are tubes around the skeleton, twigs textured planes.

#pragma once

#include <random>
#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

#include "vegetation/tree_config.hpp"
#include "vegetation/tree_generator.hpp"
#include "vegetation/tree_mesh.hpp"

namespace vegetation {

// one instance for skeleton, generates all lods
class TreeMeshGenerator {
    public:
        TreeMeshGenerator(const TreeConfig& config, const std::vector<TreeNode>& nodes);

        // same seed for all lods
        TreeMesh generate(const TreeLod& lod, int seed);

    private:
        static constexpr int TWIGS_PER_NODE = 2;
        // branches from this radius have all sides of the level, meters
        static constexpr float FULL_SIDES_RADIUS = 0.08f;

        const TreeConfig& config;
        std::vector<TreeNode> nodes;
        // thickest child of each node, continues its branch, -1 for tips
        std::vector<int> mainChild;

        TreeMesh mesh;

        // splits skeleton into branches, each is tube
        void addBranches(const TreeLod& lod);
        // rings of vertices around the path, connected with triangles
        void addTube(const std::vector<TreeNode>& path, const TreeLod& lod);
        // places twigs on thin branches
        void addTwigs(const TreeLod& lod, int seed);
        // one plane, starts at position and grows along, side is width
        void addTwig(const glm::vec3& position, const glm::vec3& along, const glm::vec3& side, float scale);

        // from the crown center
        glm::vec3 crownDirection(const glm::vec3& position) const;
        // replaces shadows between leaves, dark center, bright surface
        float crownLight(const glm::vec3& position) const;
};

}
