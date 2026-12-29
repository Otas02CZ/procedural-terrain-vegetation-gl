// FILE: app.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Application management, input, gui, gl context, window, ...

#include "app.hpp"

namespace core {

// gl debug messages
#ifndef NDEBUG
static void GLAD_API_PTR onGlMessage(GLenum, GLenum, GLuint, GLenum severity, GLsizei, const GLchar* message, const void*) {
    if (severity != GL_DEBUG_SEVERITY_NOTIFICATION) {
        std::cout << "GL: " << message << std::endl;
    }
}
#endif

App::App() {
    initWindow();
    initGui();
    setMouseCaptured(true);

    scene = std::make_unique<scene::Scene>(WIDTH, HEIGHT);
}

App::~App() {
    // gl objects first
    scene.reset();

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    SDL_GL_DestroyContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void App::initWindow() {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) {
        throw std::runtime_error(std::string("Failed to initialize SDL: ") + SDL_GetError());
    }

    // attributes first
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
#ifndef NDEBUG
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_DEBUG_FLAG);
#endif

    // window
    window = SDL_CreateWindow("PGR", WIDTH, HEIGHT, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    if (!window) {
        throw std::runtime_error(std::string("Failed to create window: ") + SDL_GetError());
    }

    // context
    context = SDL_GL_CreateContext(window);
    if (!context) {
        throw std::runtime_error(std::string("Failed to create OpenGL context: ") + SDL_GetError());
    }
    
    // glad setup
    if (!gladLoadGL(reinterpret_cast<GLADloadfunc>(SDL_GL_GetProcAddress))) {
        throw std::runtime_error("Failed to initialize GLAD");
    }
    SDL_GL_SetSwapInterval(1);

#ifndef NDEBUG
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(onGlMessage, nullptr);
#endif

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
}

void App::initGui() {
    ImGui::CreateContext();
    ImGui::GetIO().IniFilename = nullptr;
    ImGui_ImplSDL3_InitForOpenGL(window, context);
    ImGui_ImplOpenGL3_Init("#version 460 core");
}

void App::setMouseCaptured(bool captured) {
    mouseCaptured = captured;
    SDL_SetWindowRelativeMouseMode(window, captured);

    // captured mouse does not influence gui
    if (captured) {
        ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NoMouse;
    }
    else {
        ImGui::GetIO().ConfigFlags &= ~ImGuiConfigFlags_NoMouse;
    }
}

void App::run() {
    uint64_t lastFrame = SDL_GetTicksNS();

    // main loop
    while (running) {
        uint64_t currentFrame = SDL_GetTicksNS();
        float delta = (currentFrame - lastFrame) / 1e9f;
        lastFrame = currentFrame;

        handleEvents();
        if (!ImGui::GetIO().WantCaptureKeyboard) {
            scene->getCamera().processKeyboard(delta);
        }

        scene->render();
        renderGui();

        SDL_GL_SwapWindow(window);
    }
}

void App::handleEvents()
{
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        ImGui_ImplSDL3_ProcessEvent(&event);

        if (event.type == SDL_EVENT_QUIT) {
            running = false;
        }
        if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
            int width, height;
            SDL_GetWindowSizeInPixels(window, &width, &height);
            // size can be 0 when minimized
            if (width > 0 && height > 0) {
                glViewport(0, 0, width, height);
                scene->getCamera().onWindowResized(width, height);
            }
        }
        if (event.type == SDL_EVENT_KEY_DOWN) {
            if (event.key.key == SDLK_ESCAPE) {
                setMouseCaptured(!mouseCaptured);
            }
        }
        if (event.type == SDL_EVENT_MOUSE_MOTION) {
            if (mouseCaptured) {
                scene->getCamera().onMouseMotion(event);
            }
        }
    }
}

void App::renderGui()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    gui.drawOverlay();
    // visible only when the mouse is free
    if (!mouseCaptured) {
        gui.drawMenu(*scene);
    }

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

}
