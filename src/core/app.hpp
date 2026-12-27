// FILE: app.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Application management, input, gui, gl context, window, ...

#pragma once

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include <SDL3/SDL.h>
#include <glad/gl.h>

#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_opengl3.h>

#include "core/camera.hpp"
#include "rendering/shader.hpp"
#include "terrain/basic_terrain.hpp"

namespace app {

class App {
    public:
        App();
        ~App();
        App(const App&) = delete;
        App& operator=(const App&) = delete;
        void run();
    
    private:
        static constexpr int WIDTH = 1600;
        static constexpr int HEIGHT = 900;

        SDL_Window* window = nullptr;
        SDL_GLContext context = nullptr;

        // todo move to scene
        std::unique_ptr<camera::Camera> camera;
        std::unique_ptr<BasicTerrain> terrain;
        std::unique_ptr<shader::Shader> shader;

        bool running = true;
        bool mouseCaptured = true;

        void initWindow();
        void initGui();
        void setMouseCaptured(bool captured);
        void handleEvents();
        void renderGui();
};

}
