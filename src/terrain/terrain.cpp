// FILE: terrain.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Terrain, owns heightmap, its texture rep and draws it with tessellation.

#include "terrain.hpp"

namespace terrain {

Terrain::Terrain(const TerrainSettings& settings)
    : heightmap(TerrainGenerator().generate(settings)),
    albedoMaps({"terrain/grass_albedo.jpg", "terrain/forest_albedo.jpg", "terrain/rock_albedo.jpg"},
               {"terrain/grass_height.jpg", "terrain/forest_height.jpg", "terrain/rock_height.jpg"}, true),
    normalMaps({"terrain/grass_normal.jpg", "terrain/forest_normal.jpg", "terrain/rock_normal.jpg"}, {}, false) {
    // no vertex data, patches created in vertex shader
    glCreateVertexArrays(1, &vao);
    uploadHeightmap();
}

Terrain::~Terrain() {
    glDeleteTextures(1, &texture);
    glDeleteVertexArrays(1, &vao);
}

void Terrain::regenerate(const TerrainSettings& settings) {
    heightmap = TerrainGenerator().generate(settings);
    uploadHeightmap();
}

void Terrain::draw(const rendering::Shader& shader, float detail) const {
    // round up
    int patchCount = (heightmap.getResolution() - 1 + PATCH_SIZE - 1) / PATCH_SIZE;

    shader.setInt("heightmap", 0);
    // unit 1, age map later
    shader.setInt("albedoMaps", 2);
    shader.setInt("normalMaps", 3);
    albedoMaps.bind(2);
    normalMaps.bind(3);
    shader.setInt("patchCount", patchCount);
    shader.setFloat("worldSize", heightmap.getWorldSize());
    shader.setFloat("detail", detail);

    glBindTextureUnit(0, texture);
    glBindVertexArray(vao);
    glPatchParameteri(GL_PATCH_VERTICES, 4);
    glDrawArraysInstanced(GL_PATCHES, 0, 4, patchCount * patchCount);
}

void Terrain::uploadHeightmap() {
    int resolution = heightmap.getResolution();

    // texture size fixed, must create new one
    glDeleteTextures(1, &texture);
    glCreateTextures(GL_TEXTURE_2D, 1, &texture);
    glTextureStorage2D(texture, 1, GL_R32F, resolution, resolution);
    glTextureSubImage2D(texture, 0, 0, 0, resolution, resolution, GL_RED, GL_FLOAT, heightmap.getData().data());

    glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTextureParameteri(texture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(texture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}

}
