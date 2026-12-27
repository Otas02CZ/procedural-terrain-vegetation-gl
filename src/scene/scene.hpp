// FILE: scene.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Manages rendered scene, draws terrain directly for now.

#pragma once

#include <vector>

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "core/camera.hpp"
#include "rendering/shader.hpp"
#include "terrain/basic_terrain.hpp"

namespace scene {

class Scene {
    public:
        Scene(int width, int height);

        void render();

        camera::Camera& getCamera();

    private:
        camera::Camera camera;
        BasicTerrain terrain;
        shader::Shader terrainShader;

        // todo replace with sun in frame uniforms
        std::vector<float> lightPosition = {200.0f, 500.0f, 200.0f};
        std::vector<float> lightColor = {1.0f, 1.0f, 1.0f};
};

}
