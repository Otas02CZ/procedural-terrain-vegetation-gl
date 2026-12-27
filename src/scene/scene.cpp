// FILE: scene.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Manages rendered scene, draws terrain directly for now.

#include "scene.hpp"

namespace scene {

Scene::Scene(int width, int height)
    : camera(glm::vec3(0.0f, 10.0f, 0.0f), 0.0f, -90.0f, 45.0f, width, height),
      terrain(512, 512, 1.0f, 50.0f, 1.0f),
      terrainShader("terrain.vert", "terrain.frag") {
}

void Scene::render() {
    glClearColor(0.5, 0.5, 0.5, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    uploadFrameUniforms();

    // simple terrain
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(-256.0f, 0, -256.0f));
    terrainShader.activate();
    terrainShader.setMat4("model", model);
    terrain.draw();
}

void Scene::uploadFrameUniforms() {
    float azimuth = glm::radians(sun.azimuth);
    float elevation = glm::radians(sun.elevation);
    glm::vec3 sunDirection(
        glm::cos(elevation) * glm::cos(azimuth),
        glm::sin(elevation),
        glm::cos(elevation) * glm::sin(azimuth));
    float time = SDL_GetTicks() / 1000.0f;

    rendering::FrameUniforms uniforms;
    uniforms.view = camera.getViewMatrix();
    uniforms.projection = camera.getProjectionMatrix();
    uniforms.viewProjection = camera.getViewProjectionMatrix();
    uniforms.cameraPosition = glm::vec4(camera.getPosition(), time);
    uniforms.sunDirection = glm::vec4(sunDirection, 0.0f);
    uniforms.sunColor = glm::vec4(sun.color, sun.ambient);
    frameUniforms.upload(uniforms);
}

camera::Camera& Scene::getCamera() {
    return camera;
}

}
