// FILE: water.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Water surface of lakes, tiles, textures, rendering.

#include "water.hpp"

namespace water {

// noise that continues on the other side of the texture, uv is 0 to 1
// noise is blended with its copies shifted by the whole texture
static float repeatingNoise(const FastNoiseLite& noise, const glm::vec2& uv, float wavesPerSide) {
    glm::vec2 blend = glm::smoothstep(0.0f, 1.0f, uv);
    float value = 0.0f;
    float squaredWeights = 0.0f;

    for (int copyY = 0; copyY < 2; copyY++) {
        for (int copyX = 0; copyX < 2; copyX++) {
            float weightX = copyX == 0 ? 1.0f - blend.x : blend.x;
            float weightY = copyY == 0 ? 1.0f - blend.y : blend.y;
            float weight = weightX * weightY;

            glm::vec2 position = (uv - glm::vec2(copyX, copyY)) * wavesPerSide;
            value += weight * noise.GetNoise(position.x, position.y);
            squaredWeights += weight * weight;
        }
    }

    // average of more noises is flatter than one, this returns the original height
    return value / glm::sqrt(squaredWeights);
}

Water::Water(const terrain::Terrain& terrain) {
    // no vertex data, corners of a tile are created in the vertex shader
    // both attributes are read once per tile, from the only buffer
    glCreateVertexArrays(1, &vao);
    glCreateBuffers(1, &tileBuffer);
    glVertexArrayVertexBuffer(vao, 0, tileBuffer, 0, sizeof(Tile));
    glVertexArrayBindingDivisor(vao, 0, 1);

    glEnableVertexArrayAttrib(vao, 0);
    glVertexArrayAttribFormat(vao, 0, 2, GL_FLOAT, GL_FALSE, offsetof(Tile, corner));
    glVertexArrayAttribBinding(vao, 0, 0);
    glEnableVertexArrayAttrib(vao, 1);
    glVertexArrayAttribFormat(vao, 1, 1, GL_FLOAT, GL_FALSE, offsetof(Tile, level));
    glVertexArrayAttribBinding(vao, 1, 0);

    createWaveTexture();
    generate(terrain);
}

Water::~Water() {
    glDeleteTextures(1, &waveTexture);
    glDeleteTextures(1, &depthTexture);
    glDeleteBuffers(1, &tileBuffer);
    glDeleteVertexArrays(1, &vao);
}

void Water::generate(const terrain::Terrain& terrain) {
    const terrain::Heightmap& heightmap = terrain.getHeightmap();
    const terrain::Heightmap& waterMap = terrain.getWaterMap();
    worldSize = heightmap.getWorldSize();
    int resolution = heightmap.getResolution();
    int tilesPerSide = static_cast<int>(worldSize / TILE_SIZE);
    int samplesPerTile = static_cast<int>(TILE_SIZE / heightmap.getSpacing());

    std::vector<float> depth(resolution * resolution, 0.0f);
    // index of the tile and its water level
    // two lakes with different levels can share a tile, it is drawn for each of them
    std::set<std::pair<int, float>> wetTiles;

    for (int z = 0; z < resolution; z++) {
        for (int x = 0; x < resolution; x++) {
            float level = waterMap.getHeight(x, z);
            float ground = heightmap.getHeight(x, z);
            if (level <= ground) {
                continue;
            }
            depth[z * resolution + x] = level - ground;

            // sample on the border of tiles belongs to all of them, shore continues behind it
            for (int tileZ : {(z - 1) / samplesPerTile, z / samplesPerTile}) {
                for (int tileX : {(x - 1) / samplesPerTile, x / samplesPerTile}) {
                    wetTiles.insert({tileZ * tilesPerSide + tileX, level});
                }
            }
        }
    }

    // index to position in the world, center is at 0, 0
    std::vector<Tile> tiles;
    for (const auto& [index, level] : wetTiles) {
        glm::vec2 corner = glm::vec2(index % tilesPerSide, index / tilesPerSide) * TILE_SIZE - worldSize * 0.5f;
        tiles.push_back({corner, level});
    }

    uploadTiles(tiles);
    uploadDepth(depth, resolution);
}

void Water::draw(const rendering::Shader& shader, const WaterSettings& settings) const {
    shader.setInt("waterDepth", 0);
    shader.setInt("waveMap", 1);
    glBindTextureUnit(0, depthTexture);
    glBindTextureUnit(1, waveTexture);

    shader.setFloat("tileSize", TILE_SIZE);
    shader.setFloat("worldSize", worldSize);
    shader.setFloat("detail", settings.detail);
    shader.setFloat("waveHeight", settings.waveHeight);
    shader.setFloat("waveLength", settings.waveLength);
    shader.setFloat("waveSpeed", settings.waveSpeed);

    // mix with the already drawn picture, alpha is the opacity of the water
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // one instance is one tile, a patch with 4 corners
    glBindVertexArray(vao);
    glPatchParameteri(GL_PATCH_VERTICES, 4);
    glDrawArraysInstanced(GL_PATCHES, 0, 4, tileCount);

    glDisable(GL_BLEND);
}

void Water::uploadTiles(const std::vector<Tile>& tiles) {
    tileCount = static_cast<int>(tiles.size());
    glNamedBufferData(tileBuffer, tiles.size() * sizeof(Tile), tiles.data(), GL_STATIC_DRAW);
}

void Water::uploadDepth(const std::vector<float>& depth, int resolution) {
    // texture size fixed, must create new one
    glDeleteTextures(1, &depthTexture);
    glCreateTextures(GL_TEXTURE_2D, 1, &depthTexture);
    glTextureStorage2D(depthTexture, 1, GL_R32F, resolution, resolution);
    glTextureSubImage2D(depthTexture, 0, 0, 0, resolution, resolution, GL_RED, GL_FLOAT, depth.data());

    glTextureParameteri(depthTexture, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(depthTexture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTextureParameteri(depthTexture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(depthTexture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}

void Water::createWaveTexture() {
    FastNoiseLite noise;
    noise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    noise.SetFrequency(1.0f);
    noise.SetFractalType(FastNoiseLite::FractalType_FBm);
    noise.SetFractalOctaves(4);

    // firstly wave heights
    const int size = WAVE_RESOLUTION;
    std::vector<float> heights(size * size);
    float sum = 0.0f;
    float sumOfSquares = 0.0f;
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            glm::vec2 uv = glm::vec2(x, y) / static_cast<float>(size);
            float height = repeatingNoise(noise, uv, WAVES_PER_SIDE);
            heights[y * size + x] = height;
            sum += height;
            sumOfSquares += height * height;
        }
    }

    // then move the average to 0, so the waves do not change the water level
    // scale the height of a typical wave to 1, it is about 4 times the standard deviation
    float average = sum / heights.size();
    float deviation = glm::sqrt(sumOfSquares / heights.size() - average * average);
    for (float& height : heights) {
        height = (height - average) / (4.0f * deviation);
    }

    // calculate slopes from neighbors, on the edge they are on the other side of the texture
    // unit is height change per whole texture, 2 pixels are between the neighbors
    std::vector<glm::vec4> pixels(size * size);
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            float left = heights[y * size + (x + size - 1) % size];
            float right = heights[y * size + (x + 1) % size];
            float back = heights[(y + size - 1) % size * size + x];
            float front = heights[(y + 1) % size * size + x];
            float slopeX = (right - left) * size / 2.0f;
            float slopeY = (front - back) * size / 2.0f;
            pixels[y * size + x] = glm::vec4(heights[y * size + x], slopeX, slopeY, 0.0f);
        }
    }

    // upload, all mipmaps from 512 to 1 pixel
    // small waves are averaged out in them, distant water does not shimmer
    glCreateTextures(GL_TEXTURE_2D, 1, &waveTexture);
    glTextureStorage2D(waveTexture, 10, GL_RGBA16F, size, size);
    glTextureSubImage2D(waveTexture, 0, 0, 0, size, size, GL_RGBA, GL_FLOAT, pixels.data());
    glGenerateTextureMipmap(waveTexture);

    glTextureParameteri(waveTexture, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTextureParameteri(waveTexture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTextureParameteri(waveTexture, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTextureParameteri(waveTexture, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTextureParameterf(waveTexture, GL_TEXTURE_MAX_ANISOTROPY, 8.0f);
}

}
