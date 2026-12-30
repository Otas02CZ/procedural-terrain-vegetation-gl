// FILE: grass.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Grass vegetation, setup, placement, buffers, rendering.

#include "grass.hpp"

namespace vegetation {

// shader input made of floats, offset is in bytes from the start of the struct
// similar to trees
static void addAttribute(GLuint vao, GLuint location, GLint floats, GLuint offset) {
    glEnableVertexArrayAttrib(vao, location);
    glVertexArrayAttribFormat(vao, location, floats, GL_FLOAT, GL_FALSE, offset);
    glVertexArrayAttribBinding(vao, location, 0);
}

Grass::Grass(const VegetationSettings& settings, const terrain::Terrain& terrain, const terrain::TerrainSettings& terrainSettings)
    : texture({"grass/grass_albedo.jpg"}, {"grass/grass_opacity.jpg"}, true) {
    glCreateVertexArrays(1, &vao);
    addAttribute(vao, 0, 3, offsetof(GrassInstance, position));
    addAttribute(vao, 1, 2, offsetof(GrassInstance, slope));
    addAttribute(vao, 2, 1, offsetof(GrassInstance, scale));
    addAttribute(vao, 3, 1, offsetof(GrassInstance, rotation));
    glVertexArrayBindingDivisor(vao, 0, 1);
    glCreateBuffers(1, &instanceBuffer);
    glVertexArrayVertexBuffer(vao, 0, instanceBuffer, 0, sizeof(GrassInstance));

    place(settings, terrain, terrainSettings);
}

Grass::~Grass() {
    glDeleteBuffers(1, &instanceBuffer);
    glDeleteVertexArrays(1, &vao);
}

void Grass::place(const VegetationSettings& settings, const terrain::Terrain& terrain, const terrain::TerrainSettings& terrainSettings) {
    std::vector<GrassInstance> instances;
    regions.clear();

    float worldSize = terrain.getHeightmap().getWorldSize();
    int side = static_cast<int>(worldSize / REGION_SIZE);
    for (int i = 0; i < side * side; i++) {
        glm::vec2 start = glm::vec2(i % side, i / side) * REGION_SIZE - worldSize * 0.5f;
        std::vector<GrassInstance> grass = Placement().placeGrass(terrain.getHeightmap(), terrain.getAgeMap(),
            terrain.getWaterMap(), terrainSettings, settings, start, REGION_SIZE, terrainSettings.seed + i);
        if (grass.empty()) {
            continue;
        }

        Region region = {grass[0].position, grass[0].position, static_cast<int>(instances.size()), static_cast<int>(grass.size())};
        for (const GrassInstance& tuft : grass) {
            region.low = glm::min(region.low, tuft.position);
            region.high = glm::max(region.high, tuft.position);
        }
        regions.push_back(region);
        instances.insert(instances.end(), grass.begin(), grass.end());
    }
    glNamedBufferData(instanceBuffer, instances.size() * sizeof(GrassInstance), instances.data(), GL_STATIC_DRAW);
}

void Grass::draw(const rendering::Shader& shader, const glm::vec3& cameraPosition, const VegetationSettings& settings) const {
    shader.setInt("grassMap", 0);
    shader.setFloat("grassDistance", settings.grassDistance);
    texture.bind(0);
    glBindVertexArray(vao);

    glDisable(GL_CULL_FACE);
    for (const Region& region : regions) {
        // closest point of the region, camera can be inside
        glm::vec3 closest = glm::clamp(cameraPosition, region.low, region.high);
        if (glm::distance(cameraPosition, closest) < settings.grassDistance) {
            glDrawArraysInstancedBaseInstance(GL_TRIANGLES, 0, VERTEX_COUNT, region.instanceCount, region.firstInstance);
        }
    }
    glEnable(GL_CULL_FACE);
}


}
