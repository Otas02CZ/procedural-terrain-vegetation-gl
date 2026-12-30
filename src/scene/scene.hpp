// FILE: scene.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Manages rendered scene. Contains terrain, trees and grass.

#pragma once

#include <SDL3/SDL.h>
#include <glad/gl.h>
#include <glm/glm.hpp>

#include "core/camera.hpp"
#include "rendering/frame_uniforms.hpp"
#include "rendering/shader.hpp"
#include "rendering/shadow_map.hpp"
#include "scene/settings.hpp"
#include "terrain/terrain.hpp"
#include "vegetation/trees.hpp"
#include "vegetation/grass.hpp"

namespace scene {

class Scene {
    public:
        Scene(int width, int height);

        void render();

        // with current settings
        void regenerateTerrain();
        void regenerateVegetation();

        core::Camera& getCamera();
        // edited by gui
        SceneSettings& getSettings();

    private:
        SceneSettings settings;

        core::Camera camera;
        terrain::Terrain terrain;
        // vegetation, its rendering
        vegetation::Grass grass;
        vegetation::Trees trees;
        rendering::Shader terrainShader;
        rendering::Shader terrainShadowShader;
        rendering::Shader treeShader;
        rendering::Shader treeShadowShader;
        rendering::Shader grassShader;
        rendering::Shader grassShadowShader;
        // shadow mapping
        rendering::ShadowMap shadowMap;
        rendering::FrameUniformBuffer frameUniforms;

        void uploadFrameUniforms();
};

}
