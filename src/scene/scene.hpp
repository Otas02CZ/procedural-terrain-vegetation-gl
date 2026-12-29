// FILE: scene.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Manages rendered scene. Contains terrain and trees.

#pragma once

#include <cstdio>
#include <initializer_list>

#include <SDL3/SDL.h>
#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <imgui.h>

#include "core/camera.hpp"
#include "rendering/frame_uniforms.hpp"
#include "rendering/shader.hpp"
#include "rendering/shadow_map.hpp"
#include "scene/settings.hpp"
#include "terrain/terrain.hpp"
#include "vegetation/vegetation.hpp"

namespace scene {

class Scene {
    public:
        Scene(int width, int height);

        void render();
        void drawGui();

        core::Camera& getCamera();

    private:
        SceneSettings settings;

        core::Camera camera;
        terrain::Terrain terrain;
        vegetation::Vegetation vegetation;
        rendering::Shader terrainShader;
        rendering::Shader terrainShadowShader;
        rendering::Shader treeShader;
        rendering::Shader treeShadowShader;
        rendering::ShadowMap shadowMap;
        rendering::FrameUniformBuffer frameUniforms;

        void uploadFrameUniforms();
};

}
