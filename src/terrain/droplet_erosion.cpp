// FILE: droplet_erosion.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Hydraulic erosion of heightmap, simulates single water droplets.

#include "droplet_erosion.hpp"

namespace terrain {

void DropletErosion::erode(Heightmap& heightmap, const ErosionSettings& settings, int seed) {
    int resolution = heightmap.getResolution();
    // total simulated droplets
    int dropletCount = static_cast<int>(settings.dropletsPerPosition * resolution * resolution);
    std::vector<BrushSample> brush = createBrush(settings.radius);
    // random stuff, need to uniformly distribute the droplets
    std::mt19937 random(seed);
    std::uniform_real_distribution<float> randomPosition(0.0f, resolution - 2.0f);

    // run erosion for given amount of droplets
    for (int i = 0; i < dropletCount; i++) {
        float x = randomPosition(random);
        float z = randomPosition(random);
        simulateDroplet(heightmap, settings, brush, glm::vec2(x, z));
    }
}

void DropletErosion::simulateDroplet(Heightmap& heightmap, const ErosionSettings& settings, const std::vector<BrushSample>& brush, glm::vec2 position) {
    float lastPosition = heightmap.getResolution() - 1.0f;
    glm::vec2 direction(0.0f);
    float speed = 1.0f;
    float water = 1.0f;
    float sediment = 0.0f;

    // simulate droplet steps
    for (int step = 0; step < settings.maxSteps; step++) {
        // direction, downhill with some inertia
        Surface surface = sampleSurface(heightmap, position);
        direction = direction * settings.inertia - surface.gradient * (1.0f - settings.inertia);
        float length = glm::length(direction);
        // stop at flat terrain
        if (length < 0.000001f) {
            break;
        }
        direction /= length;

        // move by one spot
        glm::vec2 oldPosition = position;
        position += direction;
        // check boundaries
        if (position.x < 0.0f || position.y < 0.0f || position.x >= lastPosition || position.y >= lastPosition) {
            break;
        }

        // how much it can carry
        float heightChange = sampleSurface(heightmap, position).height - surface.height;
        float slope = -heightChange / heightmap.getSpacing();
        float capacity = glm::max(slope, settings.minSlope) * speed * water * settings.capacity;

        // uphill, fill the pit behind
        if (heightChange > 0.0f) {
            float amount = glm::min(heightChange, sediment);
            deposit(heightmap, oldPosition, amount);
            sediment -= amount;
        }
        // carries too much
        else if (sediment > capacity) {
            float amount = (sediment - capacity) * settings.depositionRate;
            deposit(heightmap, oldPosition, amount);
            sediment -= amount;
        }
        // can carry more, never dig below the next position
        else {
            float amount = glm::min((capacity - sediment) * settings.erosionRate, -heightChange);

            // fade out, holes at the border would never be filled again
            glm::vec2 border = glm::min(oldPosition, lastPosition - oldPosition);
            amount *= glm::clamp((glm::min(border.x, border.y) - settings.radius) / BORDER_FADE, 0.0f, 1.0f);

            sediment += erodeBrush(heightmap, brush, oldPosition, amount);
        }

        speed = glm::sqrt(glm::max(speed * speed - heightChange * settings.gravity, 0.0f));
        water *= 1.0f - settings.evaporation;
    }
}

// sample surface to obtain height and gradient at postion
DropletErosion::Surface DropletErosion::sampleSurface(const Heightmap& heightmap, glm::vec2 position) {
    int x = static_cast<int>(position.x);
    int z = static_cast<int>(position.y);
    float u = position.x - x;
    float v = position.y - z;

    float h00 = heightmap.getHeight(x, z);
    float h10 = heightmap.getHeight(x + 1, z);
    float h01 = heightmap.getHeight(x, z + 1);
    float h11 = heightmap.getHeight(x + 1, z + 1);

    Surface surface;
    surface.height = glm::mix(glm::mix(h00, h10, u), glm::mix(h01, h11, u), v);
    surface.gradient.x = glm::mix(h10 - h00, h11 - h01, v) / heightmap.getSpacing();
    surface.gradient.y = glm::mix(h01 - h00, h11 - h10, u) / heightmap.getSpacing();
    return surface;
}

// deposits amount of soil in 4 neighboring spots
void DropletErosion::deposit(Heightmap& heightmap, glm::vec2 position, float amount) {
    int x = static_cast<int>(position.x);
    int z = static_cast<int>(position.y);
    float u = position.x - x;
    float v = position.y - z;

    heightmap.setHeight(x, z, heightmap.getHeight(x, z) + amount * (1.0f - u) * (1.0f - v));
    heightmap.setHeight(x + 1, z, heightmap.getHeight(x + 1, z) + amount * u * (1.0f - v));
    heightmap.setHeight(x, z + 1, heightmap.getHeight(x, z + 1) + amount * (1.0f - u) * v);
    heightmap.setHeight(x + 1, z + 1, heightmap.getHeight(x + 1, z + 1) + amount * u * v);
}

// applies erosion with radial brush
float DropletErosion::erodeBrush(Heightmap& heightmap, const std::vector<BrushSample>& brush, glm::vec2 position, float amount) {
    int resolution = heightmap.getResolution();
    float removed = 0.0f;

    // brush positions
    for (const BrushSample& sample : brush) {
        int x = static_cast<int>(position.x) + sample.x;
        int z = static_cast<int>(position.y) + sample.z;
        if (x < 0 || z < 0 || x >= resolution || z >= resolution) {
            continue;
        }
        // erode from positions
        heightmap.setHeight(x, z, heightmap.getHeight(x, z) - amount * sample.weight);
        removed += amount * sample.weight;
    }
    return removed; // total
}

// radial brush with decreasing weight outwards
std::vector<DropletErosion::BrushSample> DropletErosion::createBrush(int radius) {
    std::vector<BrushSample> brush;
    float sum = 0.0f;

    for (int z = -radius; z <= radius; z++) {
        for (int x = -radius; x <= radius; x++) {
            float weight = radius - glm::length(glm::vec2(x, z));
            if (weight > 0.0f) {
                brush.push_back({x, z, weight});
                sum += weight;
            }
        }
    }
    for (BrushSample& sample : brush) {
        sample.weight /= sum;
    }
    return brush;
}

}
