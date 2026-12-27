// FILE: scene.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Manages rendered scene, draws terrain directly for now.

#pragma once

#include <SDL3/SDL.h>
#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <imgui.h>

#include "core/camera.hpp"
#include "rendering/frame_uniforms.hpp"
#include "rendering/shader.hpp"
#include "scene/settings.hpp"
#include "terrain/basic_terrain.hpp"

namespace scene {

class Scene {
    public:
        Scene(int width, int height);

        void render();
        void drawGui();

        camera::Camera& getCamera();

    private:
        camera::Camera camera;
        BasicTerrain terrain;
        shader::Shader terrainShader;
        rendering::FrameUniformBuffer frameUniforms;

        SceneSettings settings;

        void uploadFrameUniforms();
};

}
