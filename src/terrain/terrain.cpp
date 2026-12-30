// FILE: terrain.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Terrain, owns heightmap, its texture rep and draws it with tessellation.

#include "terrain.hpp"

namespace terrain {

Terrain::Terrain(const TerrainSettings& settings)
    : heightmap(TerrainGenerator().generate(settings)),
    ageMap(TerrainGenerator().generateAgeMap(settings)),
    waterMap(LakeGenerator().generate(heightmap, settings.lakes)),
    albedoMaps({"terrain/grass_albedo.jpg", "terrain/forest_albedo.jpg", "terrain/rock_albedo.jpg"},
               {"terrain/grass_height.jpg", "terrain/forest_height.jpg", "terrain/rock_height.jpg"}, true),
    normalMaps({"terrain/grass_normal.jpg", "terrain/forest_normal.jpg", "terrain/rock_normal.jpg"}, {}, false) {
    // no vertex data, patches created in vertex shader
    glCreateVertexArrays(1, &vao);
    uploadMap(heightmap, heightTexture);
    uploadMap(ageMap, ageTexture);
}

Terrain::~Terrain() {
    glDeleteTextures(1, &heightTexture);
    glDeleteTextures(1, &ageTexture);
    glDeleteVertexArrays(1, &vao);
}

void Terrain::regenerate(const TerrainSettings& settings) {
    heightmap = TerrainGenerator().generate(settings);
    ageMap = TerrainGenerator().generateAgeMap(settings);
    regenerateLakes(settings.lakes);
    uploadMap(heightmap, heightTexture);
    uploadMap(ageMap, ageTexture);
}

void Terrain::regenerateLakes(const LakeSettings& settings) {
    waterMap = LakeGenerator().generate(heightmap, settings);
}

void Terrain::draw(const rendering::Shader& shader, const TerrainSettings& settings) const {
    // round up
    int patchCount = (heightmap.getResolution() - 1 + PATCH_SIZE - 1) / PATCH_SIZE;

    shader.setInt("heightmap", 0);
    shader.setInt("ageMap", 1);
    shader.setInt("albedoMaps", 2);
    shader.setInt("normalMaps", 3);
    albedoMaps.bind(2);
    normalMaps.bind(3);
    shader.setInt("patchCount", patchCount);
    shader.setFloat("worldSize", heightmap.getWorldSize());
    shader.setFloat("detail", settings.detail);

    const MaterialSettings& material = settings.material;
    shader.setFloat("slopeLow", material.slopeLow);
    shader.setFloat("slopeHigh", material.slopeHigh);
    shader.setFloat("ageLow", material.ageLow);
    shader.setFloat("ageHigh", material.ageHigh);
    shader.setFloat("groundScale", material.groundScale);
    shader.setFloat("rockScale", material.rockScale);

    glBindTextureUnit(0, heightTexture);
    glBindTextureUnit(1, ageTexture);
    glBindVertexArray(vao);
    glPatchParameteri(GL_PATCH_VERTICES, 4);
    glDrawArraysInstanced(GL_PATCHES, 0, 4, patchCount * patchCount);
}

const Heightmap& Terrain::getHeightmap() const {
    return heightmap;
}

const Heightmap& Terrain::getAgeMap() const {
    return ageMap;
}

const Heightmap& Terrain::getWaterMap() const {
    return waterMap;
}

void Terrain::uploadMap(const Heightmap& map, GLuint& mapTexture) {
    int resolution = map.getResolution();

    // texture size fixed, must create new one
    glDeleteTextures(1, &mapTexture);
    glCreateTextures(GL_TEXTURE_2D, 1, &mapTexture);
    glTextureStorage2D(mapTexture, 1, GL_R32F, resolution, resolution);
    glTextureSubImage2D(mapTexture, 0, 0, 0, resolution, resolution, GL_RED, GL_FLOAT, map.getData().data());

    glTextureParameteri(mapTexture, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(mapTexture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTextureParameteri(mapTexture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(mapTexture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}

}
