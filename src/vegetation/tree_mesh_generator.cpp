// FILE: tree_mesh_generator.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Generates tree meshes from a tree skeleton.
//       Branches are tubes around the skeleton, twigs textured planes.

#include "tree_mesh_generator.hpp"

namespace vegetation {

// any direction perpendicular to given, horizontal unless it points up or down
static glm::vec3 perpendicular(const glm::vec3& direction) {
    // cross product needs two
    glm::vec3 other = glm::abs(direction.y) < 0.9f ? glm::vec3(0.0f, 1.0f, 0.0f) : glm::vec3(1.0f, 0.0f, 0.0f);
    return glm::normalize(glm::cross(direction, other));
}

TreeMeshGenerator::TreeMeshGenerator(const TreeConfig& config, const std::vector<TreeNode>& nodes)
    : config(config), nodes(nodes), mainChild(nodes.size(), -1) {
    // find the thickest child of each node
    for (int i = 1; i < static_cast<int>(nodes.size()); i++) {
        int& child = mainChild[nodes[i].parent];
        if (child < 0 || nodes[i].radius > nodes[child].radius) {
            child = i;
        }
    }
}

TreeMesh TreeMeshGenerator::generate(const TreeLod& lod, int seed) {
    mesh = TreeMesh();
    addBranches(lod);
    addTwigs(lod, seed);
    return mesh;
}

void TreeMeshGenerator::addBranches(const TreeLod& lod) {
    for (int i = 0; i < static_cast<int>(nodes.size()); i++) {
        int parent = nodes[i].parent;
        // branch starts at the root or at a side child
        // main children are already part of the branch of their parent
        bool isMainChild = parent >= 0 && mainChild[parent] == i;
        if (isMainChild || nodes[i].radius < lod.minRadius) {
            continue;
        }

        std::vector<TreeNode> path;
        // side branch starts inside of the parent branch, no gap between them
        if (parent >= 0) {
            path.push_back({nodes[parent].position, -1, nodes[i].radius});
        }

        // follow the thickest children up to the tip
        int node = i;
        for (int step = 0; node >= 0; step++) {
            int next = mainChild[node];
            // too thin for this level, branch ends here
            if (next >= 0 && nodes[next].radius < lod.minRadius) {
                next = -1;
            }
            // last node is always kept
            if (next < 0 || step % lod.nodeStep == 0) {
                path.push_back(nodes[node]);
            }
            node = next;
        }

        // tube needs at least two rings
        if (path.size() > 1) {
            // narrow end
            path.back().radius *= 0.3f;
            addTube(path, lod);
        }
    }
}

void TreeMeshGenerator::addTube(const std::vector<TreeNode>& path, const TreeLod& lod) {
    float radius = path[0].radius;
    // thin branches need fewer sides
    int sides = glm::clamp(static_cast<int>(lod.sides * radius / FULL_SIDES_RADIUS), 3, lod.sides);
    // bark texture repeats about every meter
    // whole number around the branch, otherwise there is a seam
    float tiles = glm::max(1.0f, glm::round(glm::two_pi<float>() * radius));

    int count = static_cast<int>(path.size());
    float length = 0.0f; // from the start of the branch
    glm::vec3 side = perpendicular(glm::normalize(path[1].position - path[0].position));

    for (int i = 0; i < count; i++) {
        // ring direction, average of the segments before and after it
        glm::vec3 previous = path[glm::max(i - 1, 0)].position;
        glm::vec3 next = path[glm::min(i + 1, count - 1)].position;
        glm::vec3 direction = glm::normalize(next - previous);
        length += glm::distance(path[i].position, previous);

        // two axes of the ring, side is taken from the previous ring and only
        // made perpendicular to the new direction, otherwise the tube would twist
        side = glm::normalize(side - direction * glm::dot(side, direction));
        glm::vec3 otherSide = glm::cross(direction, side);
        float brightness = crownLight(path[i].position);

        // first vertex is repeated at the end with different uv
        for (int j = 0; j <= sides; j++) {
            float angle = glm::two_pi<float>() * j / sides;
            glm::vec3 normal = glm::cos(angle) * side + glm::sin(angle) * otherSide;
            glm::vec3 uv(tiles * j / sides, length, config.skin.barkLayer);

            unsigned int current = static_cast<unsigned int>(mesh.vertices.size());
            mesh.vertices.push_back({path[i].position + normal * path[i].radius, normal, uv, brightness, 0.0f});

            // two triangles between this, previous vertex and the ring below
            if (i > 0 && j > 0) {
                unsigned int below = current - (sides + 1);
                mesh.indices.insert(mesh.indices.end(), {below - 1, below, current, below - 1, current, current - 1});
            }
        }
    }
}

void TreeMeshGenerator::addTwigs(const TreeLod& lod, int seed) {
    std::mt19937 random(seed);
    std::uniform_real_distribution<float> randomSigned(-1.0f, 1.0f);
    bool conifer = config.type == TreeType::CONIFER;
    // lower lods have less twigs but larger
    float lodScale = glm::pow(static_cast<float>(lod.twigStep), 0.4f);
    int index = 0;

    for (int i = 1; i < static_cast<int>(nodes.size()); i++) {
        if (nodes[i].radius > config.maxTwigRadius) {
            continue;
        }
        glm::vec3 branch = glm::normalize(nodes[i].position - nodes[nodes[i].parent].position);

        for (int j = 0; j < TWIGS_PER_NODE; j++) {
            // always sample random numbers, but skip if needed, levels would differ otherwise
            glm::vec3 offset(randomSigned(random), randomSigned(random), randomSigned(random));
            float angle = randomSigned(random);
            float scale = 1.0f + 0.25f * randomSigned(random);
            if (index++ % lod.twigStep != 0) {
                continue;
            }

            // conifers have flat branches, twigs almost horizontal
            // deciduous are rotated in all directions
            if (conifer) {
                offset.y *= 0.3f;
                angle *= 0.4f;
            }
            else {
                angle *= glm::pi<float>();
            }

            // grows roughly in the direction of the branch
            glm::vec3 along = glm::normalize(branch + 0.9f * offset);
            // rotate the plane around it
            glm::vec3 side = perpendicular(along);
            side = glm::cos(angle) * side + glm::sin(angle) * glm::cross(along, side);
            addTwig(nodes[i].position, along, side, scale * lodScale);
        }
    }
}

void TreeMeshGenerator::addTwig(const glm::vec3& position, const glm::vec3& along, const glm::vec3& side, float scale) {
    glm::vec2 size = config.skin.twigSize * scale;

    // normal is a mix of plane and crown
    glm::vec3 middle = position + along * size.y * 0.5f;
    // small offset, center of the crown has no direction
    glm::vec3 outside = glm::normalize(crownDirection(middle) + glm::vec3(0.0f, 0.001f, 0.0f));
    glm::vec3 plane = glm::normalize(glm::cross(side, along));
    // using side that faces out of crown
    if (glm::dot(plane, outside) < 0.0f) {
        plane = -plane;
    }
    glm::vec3 normal = glm::normalize(plane + 1.5f * outside);

    // corners are also uv, twig grows from the bottom center of the texture
    const glm::vec2 corners[] = {{0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 1.0f}};
    unsigned int first = static_cast<unsigned int>(mesh.vertices.size());
    for (const glm::vec2& corner : corners) {
        glm::vec3 vertex = position + side * (corner.x - 0.5f) * size.x + along * corner.y * size.y;
        glm::vec3 uv(corner, config.skin.twigLayer);
        mesh.vertices.push_back({vertex, normal, uv, crownLight(vertex), 1.0f});
    }
    mesh.indices.insert(mesh.indices.end(), {first, first + 1, first + 2, first, first + 2, first + 3});
}

glm::vec3 TreeMeshGenerator::crownDirection(const glm::vec3& position) const {
    // 0 at the bottom of the crown, 1 at the top
    float height = (position.y - config.trunkHeight) / config.crownHeight;
    glm::vec3 direction(position.x / config.crownRadius, 0.0f, position.z / config.crownRadius);

    if (config.type == TreeType::CONIFER) {
        // cone, gets narrower to the top, points away from the trunk and slightly up
        direction /= glm::max(1.0f - height, 0.1f);
        direction.y = 0.4f * glm::length(direction);
    }
    else {
        // ellipsoid, points away from its center
        direction.y = 2.0f * height - 1.0f;
    }
    return direction;
}

float TreeMeshGenerator::crownLight(const glm::vec3& position) const {
    float depth = glm::min(glm::length(crownDirection(position)), 1.0f);
    return glm::mix(0.25f, 1.0f, depth * depth);
}

}
