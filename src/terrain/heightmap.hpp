// FILE: heightmap.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Terrain heightmap, square of height values.

#pragma once

#include <vector>

#include <glm/glm.hpp>

namespace terrain {

class Heightmap {
    public:
        Heightmap(float worldSize, float spacing);

        float getHeight(int x, int z) const;
        void setHeight(int x, int z, float value);
        // interpolated between samples, world position in meters
        float sample(float x, float z) const;

        // samples per side
        int getResolution() const;
        float getWorldSize() const;
        float getSpacing() const;
        const std::vector<float>& getData() const;

    private:
        float worldSize;
        float spacing;
        int resolution;
        std::vector<float> data;
};

}
