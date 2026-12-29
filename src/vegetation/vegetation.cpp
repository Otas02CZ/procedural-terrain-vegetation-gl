// FILE: vegetation.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Tree models, their instances on the terrain and rendering.
//       Models generated once.

#include "vegetation.hpp"

namespace vegetation {

// vertex array bindings, one for each buffer
static constexpr GLuint VERTEX_BINDING = 0;
static constexpr GLuint INSTANCE_BINDING = 1;

// shader input made of floats, offset is in bytes from the start of the struct
static void addAttribute(GLuint vao, GLuint binding, GLuint location, GLint floats, GLuint offset) {
    glEnableVertexArrayAttrib(vao, location);
    glVertexArrayAttribFormat(vao, location, floats, GL_FLOAT, GL_FALSE, offset);
    glVertexArrayAttribBinding(vao, location, binding);
}

Vegetation::Vegetation(const VegetationSettings& settings, const terrain::Terrain& terrain, const terrain::TerrainSettings& terrainSettings)
    // order must match layers in tree_config.cpp, bark has no opacity
    : textures({"trees/oak_bark.jpg", "trees/grey_bark.jpg", "trees/fir_bark.jpg",
                "trees/beech_twig_albedo.jpg", "trees/broad_twig_albedo.jpg", "trees/fir_twig_albedo.jpg"},
               {"", "", "",
                "trees/beech_twig_opacity.jpg", "trees/broad_twig_opacity.jpg", "trees/fir_twig_opacity.jpg"}, true) {
    createVertexArray();
    generateModels(settings);
    placeTrees(settings, terrain, terrainSettings);
}

Vegetation::~Vegetation() {
    glDeleteBuffers(1, &vertexBuffer);
    glDeleteBuffers(1, &indexBuffer);
    glDeleteBuffers(1, &instanceBuffer);
    glDeleteVertexArrays(1, &vao);
}

void Vegetation::createVertexArray() {
    glCreateVertexArrays(1, &vao);

    // locations must match tree.vert
    addAttribute(vao, VERTEX_BINDING, 0, 3, offsetof(TreeVertex, position));
    addAttribute(vao, VERTEX_BINDING, 1, 3, offsetof(TreeVertex, normal));
    addAttribute(vao, VERTEX_BINDING, 2, 3, offsetof(TreeVertex, uv));
    addAttribute(vao, VERTEX_BINDING, 3, 1, offsetof(TreeVertex, brightness));
    addAttribute(vao, VERTEX_BINDING, 4, 1, offsetof(TreeVertex, translucency));

    addAttribute(vao, INSTANCE_BINDING, 5, 3, offsetof(TreeInstance, position));
    addAttribute(vao, INSTANCE_BINDING, 6, 1, offsetof(TreeInstance, scale));
    addAttribute(vao, INSTANCE_BINDING, 7, 1, offsetof(TreeInstance, rotation));
    // moves to the next value after each tree, not after each vertex
    glVertexArrayBindingDivisor(vao, INSTANCE_BINDING, 1);

    // vertex and index buffers are attached when models are generated
    glCreateBuffers(1, &instanceBuffer);
    glVertexArrayVertexBuffer(vao, INSTANCE_BINDING, instanceBuffer, 0, sizeof(TreeInstance));
}

void Vegetation::generateModels(const VegetationSettings& settings) {
    // all meshes are stored one after another
    std::vector<TreeVertex> vertices;
    std::vector<unsigned int> indices;
    meshes.clear();
    modelsPerConfig = settings.modelsPerConfig;

    for (int config = 0; config < static_cast<int>(TREE_CONFIGS.size()); config++) {
        for (int variant = 0; variant < modelsPerConfig; variant++) {
            // different for each model
            int seed = settings.seed * 1000 + config * 100 + variant;
            std::vector<TreeNode> nodes = TreeGenerator(TREE_CONFIGS[config], seed).generate();
            TreeMeshGenerator generator(TREE_CONFIGS[config], nodes);

            for (const TreeLod& lod : TREE_LODS) {
                TreeMesh mesh = generator.generate(lod, seed);
                // starts where the previous mesh ended
                meshes.push_back({
                    static_cast<int>(indices.size()),
                    static_cast<int>(mesh.indices.size()),
                    static_cast<int>(vertices.size())});
                vertices.insert(vertices.end(), mesh.vertices.begin(), mesh.vertices.end());
                indices.insert(indices.end(), mesh.indices.begin(), mesh.indices.end());
            }
        }
    }

    // buffer size fixed, must create new ones
    glDeleteBuffers(1, &vertexBuffer);
    glDeleteBuffers(1, &indexBuffer);
    glCreateBuffers(1, &vertexBuffer);
    glCreateBuffers(1, &indexBuffer);
    glNamedBufferStorage(vertexBuffer, vertices.size() * sizeof(TreeVertex), vertices.data(), 0);
    glNamedBufferStorage(indexBuffer, indices.size() * sizeof(unsigned int), indices.data(), 0);
    glVertexArrayVertexBuffer(vao, VERTEX_BINDING, vertexBuffer, 0, sizeof(TreeVertex));
    glVertexArrayElementBuffer(vao, indexBuffer);
}

void Vegetation::placeTrees(const VegetationSettings& settings, const terrain::Terrain& terrain, const terrain::TerrainSettings& terrainSettings) {
    trees = TreePlacement().place(terrain.getHeightmap(), terrain.getAgeMap(), terrainSettings, settings, modelsPerConfig);
}

void Vegetation::update(const glm::vec3& cameraPosition, const VegetationSettings& settings) {
    // group trees by mesh, same index as in meshes
    std::vector<std::vector<TreeInstance>> groups(meshes.size());
    for (const PlacedTree& tree : trees) {
        float distance = glm::distance(cameraPosition, tree.instance.position);
        // from the simplest level, until the tree is far enough for it
        int lod = LOD_COUNT - 1;
        while (lod > 0 && distance < TREE_LODS[lod].distance * settings.lodDistance) {
            lod--;
        }
        groups[tree.model * LOD_COUNT + lod].push_back(tree.instance);
    }

    // put groups one after another to a single buffer, each is one draw call
    std::vector<TreeInstance> instances;
    instances.reserve(trees.size());
    batches.clear();
    for (int i = 0; i < static_cast<int>(groups.size()); i++) {
        if (groups[i].empty()) {
            continue;
        }
        batches.push_back({meshes[i], static_cast<int>(instances.size()), static_cast<int>(groups[i].size())});
        instances.insert(instances.end(), groups[i].begin(), groups[i].end());
    }

    // replaced each frame
    glNamedBufferData(instanceBuffer, instances.size() * sizeof(TreeInstance), instances.data(), GL_STREAM_DRAW);
}

void Vegetation::draw(const rendering::Shader& shader) const {
    shader.setInt("treeMaps", 0);
    textures.bind(0);
    glBindVertexArray(vao);

    // twigs are planes visible from both sides
    glDisable(GL_CULL_FACE);
    for (const Batch& batch : batches) {
        // in bytes, OpenGL takes it as a pointer
        const void* indexOffset = reinterpret_cast<const void*>(batch.mesh.firstIndex * sizeof(unsigned int));
        // draws the same mesh for all trees in the batch
        glDrawElementsInstancedBaseVertexBaseInstance(GL_TRIANGLES, batch.mesh.indexCount, GL_UNSIGNED_INT, indexOffset,
            batch.instanceCount, batch.mesh.baseVertex, batch.firstInstance);
    }
    glEnable(GL_CULL_FACE);
}

}
