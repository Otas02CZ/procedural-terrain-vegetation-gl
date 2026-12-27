// FILE: basic_terrain.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Generates simple noise terrain heightmap, geometry and draws it.

#include "basic_terrain.hpp"

BasicTerrain::BasicTerrain(int width, int depth, float minHeight, float maxHeight, float spacing) {
    this->width = width;
    this->depth = depth;

    heightmap.resize(width * depth);
    vertices.resize(width * depth);
    indices.reserve((width - 1) * (depth - 1) * 6);

    generateHeightmap(spacing, minHeight, maxHeight);
    createBuffers();
}

BasicTerrain::~BasicTerrain() {
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ebo);
}

void BasicTerrain::draw() const {
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, nullptr);
}

void BasicTerrain::setHeight(int x, int z, float value) {
    heightmap[z * width + x] = value;
}

float BasicTerrain::getHeight(int x, int z) const {
    return heightmap[z * width + x];
}

float BasicTerrain::getHeightClamp(int x, int z) const {
    x = std::clamp(x, 0, width - 1);
    z = std::clamp(z, 0, depth - 1);
    return getHeight(x, z);
}

void BasicTerrain::createBuffers() {
    glCreateVertexArrays(1, &vao);
    glCreateBuffers(1, &vbo);
    glCreateBuffers(1, &ebo);
    glNamedBufferData(vbo, vertices.size() * sizeof(TerrainVertex), vertices.data(), GL_STATIC_DRAW);
    glNamedBufferData(ebo, indices.size() * sizeof(std::uint32_t), indices.data(), GL_STATIC_DRAW);
    glVertexArrayVertexBuffer(vao, 0, vbo, 0, sizeof(TerrainVertex));
    glVertexArrayElementBuffer(vao, ebo);

    glEnableVertexArrayAttrib(vao, 0);
    glVertexArrayAttribFormat(vao, 0, 3, GL_FLOAT, GL_FALSE, offsetof(TerrainVertex, position));
    glVertexArrayAttribBinding(vao, 0, 0);
    glEnableVertexArrayAttrib(vao, 1);
    glVertexArrayAttribFormat(vao, 1, 3, GL_FLOAT, GL_FALSE, offsetof(TerrainVertex, normal));
    glVertexArrayAttribBinding(vao, 1, 0);
}


void BasicTerrain::generateHeightmap(float spacing, float minHeight, float maxHeight) {
    FastNoiseLite noise;
    noise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    noise.SetSeed(42);
    noise.SetFrequency(0.0075f);
    noise.SetFractalOctaves(5);
    noise.SetFractalType(FastNoiseLite::FractalType_FBm);

    // heightmap
    for (int z = 0; z < depth; z++) {
        for (int x = 0; x < width; x++) {
            float noiseValue = noise.GetNoise(x * spacing, z * spacing);
            noiseValue = (noiseValue + 1.0f) * 0.5f;
            float height = minHeight + noiseValue * (maxHeight - minHeight);
            setHeight(x, z, height);
        }
    }

    // normals and vertices
    for (int z = 0; z < depth; z++) {
        for (int x = 0; x < width; x++) {
            int index = z * width + x;

            float h = getHeight(x, z);

            glm::vec3 position(x * spacing, h, z * spacing);

            // calculate slopes from neighboring heights
            int xl = std::max(x - 1, 0);
            int xr = std::min(x + 1, width - 1);
            int zd = std::max(z - 1, 0);
            int zu = std::min(z + 1, depth - 1);

            float dx = (getHeight(xr, z) - getHeight(xl, z)) / ((xr - xl) * spacing);

            float dz = (getHeight(x, zu) - getHeight(x, zd)) / ((zu - zd) * spacing);

            glm::vec3 normal = glm::normalize(glm::vec3(-dx, 1.0f, -dz));

            vertices[index] = {position, normal};
        }
    }


    // quad indices
    for (int z = 0; z < depth - 1; z++) {
        for (int x = 0; x < width - 1; x++) {
            std::uint32_t i0 = z * width + x;
            std::uint32_t i1 = i0 + 1;
            std::uint32_t i2 = i0 + width;
            std::uint32_t i3 = i2 + 1;

            // ccw
            indices.insert(indices.end(), {
                i0, i2, i1,
                i1, i2, i3
            });
        }
    }

}
