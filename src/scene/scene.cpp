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

    // simple terrain
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(-256.0f, 0, -256.0f));
    glm::mat4 mvp = camera.getViewProjectionMatrix() * model;
    glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));
    terrainShader.activate();
    terrainShader.setMat4("mvp", mvp);
    terrainShader.setMat4("model", model);
    terrainShader.setMat3("normalMatrix", normalMatrix);
    terrainShader.setFloat("lightPosition", lightPosition);
    terrainShader.setFloat("lightColor", lightColor);
    terrainShader.setFloat("ambientStrength", 0.15f);
    terrain.draw();
}

camera::Camera& Scene::getCamera() {
    return camera;
}

}
