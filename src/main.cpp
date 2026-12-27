// FILE: main.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Application entry point.

#include <iostream>
#include <cstdint>
#include <cstddef>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <FastNoiseLite.h>

#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_opengl3.h>

#include "rendering/shader.hpp"
#include "core/camera.hpp"
#include "terrain/basic_terrain.hpp"

using namespace camera;
using namespace shader;

#define WIDTH 1600
#define HEIGHT 900

int main(int argc, char* argv[]) {
    int width = WIDTH, height = HEIGHT;

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS))
    {
        std::cout << "Failed to initialize SDL" << std::endl;
        return -1;
    }


    SDL_Window* window = SDL_CreateWindow("PGR", width, height, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    SDL_GLContext context = SDL_GL_CreateContext(window);
    bool mouseCaptured = true;
    SDL_SetWindowRelativeMouseMode(window, mouseCaptured);
    if (!gladLoadGL(reinterpret_cast<GLADloadfunc>(SDL_GL_GetProcAddress))) {
        SDL_Log("Failed to initialize GLAD");
        return -1;
    }
    SDL_GL_SetSwapInterval(1);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    Camera* camera = new Camera(glm::vec3(0.0f, 10.0f, 0.0f), 0.0f, -90.0f, 45.0f, width, height);

    BasicTerrain* terrain = new BasicTerrain(512, 512, 1.0f, 50.0f, 1.0f);
    const std::vector<TerrainVertex>& vertices = terrain->getVertices();
    const std::vector<std::uint32_t>& indices = terrain->getIndices();
    GLuint VAO, VBO, EBO;
    glCreateVertexArrays(1, &VAO);
    glCreateBuffers(1, &VBO);
    glCreateBuffers(1, &EBO);
    glNamedBufferData(VBO, vertices.size() * sizeof(TerrainVertex), vertices.data(), GL_STATIC_DRAW);
    glNamedBufferData(EBO, indices.size() * sizeof(std::uint32_t), indices.data(), GL_STATIC_DRAW);
    glVertexArrayVertexBuffer(VAO, 0, VBO, 0, sizeof(TerrainVertex));
    glVertexArrayElementBuffer(VAO, EBO);
    glEnableVertexArrayAttrib(VAO, 0);
    glVertexArrayAttribFormat(VAO, 0, 3, GL_FLOAT, GL_FALSE, offsetof(TerrainVertex, position));
    glVertexArrayAttribBinding(VAO, 0, 0);
    glEnableVertexArrayAttrib(VAO, 1);
    glVertexArrayAttribFormat(VAO, 1, 3, GL_FLOAT, GL_FALSE, offsetof(TerrainVertex, normal));
    glVertexArrayAttribBinding(VAO, 1, 0);
    Shader* shader = new Shader("res/shaders/terrain.vert", "res/shaders/terrain.frag");


    std::vector<float> lightPosition = {200.0f, 500.0f, 200.0f};
    std::vector<float> lightColor = {1.0f, 1.0f, 1.0f};

    bool running = true;
    double delta = 0.0f;
    double lastFrame = SDL_GetTicks() / 1000.0;
    SDL_Event event;

    // main loop
    while (running) {
        double time = SDL_GetTicks() / 1000.0f;
        float currentFrame = time;
        delta = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // event loop
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) { 
                running = false;
            }
            if (event.type == SDL_EVENT_WINDOW_RESIZED) {
                SDL_GetWindowSize(window, &width, &height);
                glViewport(0, 0, width, height);
                camera->onWindowResized(width, height);
            }
            bool changed = false;
            if (event.type == SDL_EVENT_KEY_DOWN) {
                if (event.key.key == SDLK_ESCAPE) {
                    mouseCaptured = !mouseCaptured;
                    SDL_SetWindowRelativeMouseMode(window, mouseCaptured);
                }
            }
            if (event.type == SDL_EVENT_MOUSE_MOTION) {
                if (mouseCaptured) {
                    camera->onMouseMotion(event);
                }
            }
        }

        camera->processKeyboard(delta);

        glm::mat4 viewProjection = camera->getViewProjectionMatrix();


        // rendering
        glClearColor(0.5, 0.5, 0.5, 1);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // simple terrain
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(-256.0f, 0, -256.0f));
        glm::mat4 mvp = viewProjection * model;
        glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));
        shader->activate();
        shader->setMat4("mvp", mvp);
        shader->setMat4("model", model);
        shader->setMat3("normalMatrix", normalMatrix);
        shader->setFloat("lightPosition", lightPosition);
        shader->setFloat("lightColor", lightColor);
        shader->setFloat("ambientStrength", 0.15f);
        glBindVertexArray(VAO);
        glDrawElements(
            GL_TRIANGLES,
            static_cast<GLsizei>(terrain->getIndices().size()),
            GL_UNSIGNED_INT,
            nullptr);

        // TODO

        SDL_GL_SwapWindow(window);
    }

    SDL_GL_DestroyContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
