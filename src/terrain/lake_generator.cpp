// FILE: lake_generator.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Finds depressions of the terrain and fills them with water.

#include "lake_generator.hpp"

namespace terrain {

// steps to the samples around, x and z
static const glm::ivec2 NEIGHBORS[4] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

Heightmap LakeGenerator::generate(const Heightmap& heightmap, const LakeSettings& settings) {
    Heightmap waterMap = fill(heightmap);
    limitSize(waterMap, heightmap, settings);
    return waterMap;
}

// priority flood
// water rises from edges inwards, lowest samples processed first
// so each depression is entered through its lowest exit, everything behind that is
// lower needs to be filled up to its height
Heightmap LakeGenerator::fill(const Heightmap& heightmap) {
    int resolution = heightmap.getResolution();
    Heightmap waterMap = heightmap;
    std::vector<bool> visited(resolution * resolution, false);

    // water height and index of the sample, greater makes the lowest one first
    using Sample = std::pair<float, int>;
    std::priority_queue<Sample, std::vector<Sample>, std::greater<Sample>> queue;

    // start with all samples on the edges
    for (int z = 0; z < resolution; z++) {
        for (int x = 0; x < resolution; x++) {
            if (x == 0 || z == 0 || x == resolution - 1 || z == resolution - 1) {
                int index = z * resolution + x;
                visited[index] = true;
                queue.push({heightmap.getHeight(x, z), index});
            }
        }
    }

    while (!queue.empty()) {
        auto [level, index] = queue.top();
        queue.pop();

        for (const glm::ivec2& step : NEIGHBORS) {
            int x = index % resolution + step.x;
            int z = index / resolution + step.y;
            if (x < 0 || z < 0 || x >= resolution || z >= resolution) {
                continue;
            }
            int neighbor = z * resolution + x;
            if (visited[neighbor]) {
                continue;
            }

            // lower than the way we came from, it is under water
            float height = glm::max(heightmap.getHeight(x, z), level);
            visited[neighbor] = true;
            waterMap.setHeight(x, z, height);
            queue.push({height, neighbor});
        }
    }

    return waterMap;
}

// iteratively shrink lakes by lowering their water height to make them fit in limits
void LakeGenerator::limitSize(Heightmap& waterMap, const Heightmap& heightmap, const LakeSettings& settings) {
    const std::vector<float>& ground = heightmap.getData();
    const std::vector<float>& water = waterMap.getData();
    int resolution = heightmap.getResolution();
    float sampleArea = heightmap.getSpacing() * heightmap.getSpacing();
    std::vector<bool> visited(resolution * resolution, false);

    for (int start = 0; start < resolution * resolution; start++) {
        // dry or part of an already checked lake
        if (visited[start] || water[start] <= ground[start]) {
            continue;
        }

        std::vector<int> lake = collectLake(waterMap, heightmap, start, visited);
        float area = lake.size() * sampleArea;
        // water level is the same in the whole lake
        float level = water[start];
        float depth = 0.0f;
        for (int index : lake) {
            depth = glm::max(depth, level - ground[index]);
        }

        if (area < settings.minArea || depth < settings.minDepth) {
            // below the deepest point, whole lake dries out
            level -= 2.0f * depth;
        } else if (area > settings.maxArea) {
            // shallow parts dry out, the lake gets smaller
            level -= LOWER_STEP * depth;
        } else {
            continue;
        }

        for (int index : lake) {
            waterMap.setHeight(index % resolution, index / resolution, glm::max(ground[index], level));
            visited[index] = false;
        }
        // check the same place again, lake can still be too large or it was split into more lakes
        // start is the first sample of the lake, so all the new ones are found
        start--;
    }
}

std::vector<int> LakeGenerator::collectLake(const Heightmap& waterMap, const Heightmap& heightmap, int start, std::vector<bool>& visited) {
    const std::vector<float>& ground = heightmap.getData();
    const std::vector<float>& water = waterMap.getData();
    int resolution = heightmap.getResolution();

    // new samples are added to the end while the loop goes through them
    std::vector<int> lake = {start};
    visited[start] = true;
    for (std::size_t i = 0; i < lake.size(); i++) {
        for (const glm::ivec2& step : NEIGHBORS) {
            // edges of the world are always dry, neighbors of a wet sample exist
            int neighbor = lake[i] + step.y * resolution + step.x;
            if (!visited[neighbor] && water[neighbor] > ground[neighbor]) {
                visited[neighbor] = true;
                lake.push_back(neighbor);
            }
        }
    }
    return lake;
}

}
