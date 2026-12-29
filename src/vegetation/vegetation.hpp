// FILE: vegetation.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Tree models, their instances on the terrain and rendering.
//       Models generated once.

#pragma once

#include <cstddef>
#include <vector>

#include <glad/gl.h>
#include <glm/glm.hpp>

#include "rendering/shader.hpp"
#include "rendering/texture_array.hpp"
#include "terrain/terrain.hpp"
#include "vegetation/tree_config.hpp"
#include "vegetation/tree_generator.hpp"
#include "vegetation/tree_mesh.hpp"
#include "vegetation/tree_mesh_generator.hpp"
#include "vegetation/tree_placement.hpp"
#include "vegetation/vegetation_settings.hpp"

namespace vegetation {

class Vegetation {
    public:
        Vegetation(const VegetationSettings& settings, const terrain::Terrain& terrain, const terrain::TerrainSettings& terrainSettings);
        ~Vegetation();
        Vegetation(const Vegetation&) = delete;
        Vegetation& operator=(const Vegetation&) = delete;

        // generate new models, must run placement afterwards
        void generateModels(const VegetationSettings& settings);
        // new positions, needed after each change of terrain or models
        void placeTrees(const VegetationSettings& settings, const terrain::Terrain& terrain, const terrain::TerrainSettings& terrainSettings);

        // chooses lod of each tree, once per frame before draw
        void update(const glm::vec3& cameraPosition, const VegetationSettings& settings);
        // shader must be active, used by both shadow and normal pass
        void draw(const rendering::Shader& shader) const;

    private:
        // one mesh, part of the shared vertex and index buffer
        struct MeshRange {
            int firstIndex;
            int indexCount;
            int baseVertex; // added to each index, meshes indexed from 0
        };

        // trees with the same mesh, one draw call
        struct Batch {
            MeshRange mesh;
            int firstInstance; // in the instance buffer
            int instanceCount;
        };

        rendering::TextureArray textures;

        // all levels of all models, model * LOD_COUNT + lod
        std::vector<MeshRange> meshes;
        // of the generated models
        int modelsPerConfig = 0;
        std::vector<PlacedTree> trees;
        // for current frame
        std::vector<Batch> batches;

        GLuint vao = 0;
        GLuint vertexBuffer = 0;
        GLuint indexBuffer = 0;
        GLuint instanceBuffer = 0;

        void createVertexArray();
};

}
