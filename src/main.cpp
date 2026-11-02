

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
#include "example/cube.hpp"

using namespace std;
using namespace camera;
using namespace shader;

#define WIDTH 1600
#define HEIGHT 900

int main(int argc, char* argv[]) {
    int width = WIDTH, height = HEIGHT;
    cout << "Hello PGR" << endl;

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS))
    {
        cout << "Failed to initialize SDL" << endl;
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

    Camera* camera = new Camera(vec3(0.0f, 0.0f, 10.0f), 0.0f, -90.0f, 45.0f, width, height);


    // testing cube
    GLuint VAO, VBO, EBO;
    glCreateVertexArrays(1, &VAO);
    glCreateBuffers(1, &VBO);
    glCreateBuffers(1, &EBO);
    glNamedBufferData(VBO, sizeof(cubeVertices), cubeVertices, GL_STATIC_DRAW);
    glNamedBufferData(EBO, sizeof(cubeIndices), cubeIndices, GL_STATIC_DRAW);
    glVertexArrayVertexBuffer(VAO, 0, VBO, 0, sizeof(Vertex));
    glVertexArrayElementBuffer(VAO, EBO);
    glEnableVertexArrayAttrib(VAO, 0);
    glVertexArrayAttribFormat(VAO, 0, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, position));
    glVertexArrayAttribBinding(VAO, 0, 0);
    glEnableVertexArrayAttrib(VAO, 1);
    glVertexArrayAttribFormat(VAO, 1, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, color));
    glVertexArrayAttribBinding(VAO, 1, 0);
    Shader* shader = new Shader("res/shaders/cube.vert", "res/shaders/cube.frag");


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

        mat4 viewProjection = camera->getViewProjectionMatrix();


        // render
        glClearColor(0.5, 0.5, 0.5, 1);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // rendering
        
        // simple cube test
        mat4 model = mat4(1.0f);
        mat4 mvp = viewProjection * model;
        shader->activate();
        shader->setMat4("mvp", mvp);
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, nullptr);

        // TODO

        SDL_GL_SwapWindow(window);
    }

    SDL_GL_DestroyContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
