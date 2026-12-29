// FILE: scene.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Manages rendered scene. Contains terrain and trees.

#include "scene.hpp"

namespace scene {

Scene::Scene(int width, int height)
    : camera(glm::vec3(0.0f, 60.0f, 0.0f), 0.0f, -90.0f, 45.0f, width, height),
    terrain(settings.terrain),
    vegetation(settings.vegetation, terrain, settings.terrain),
    terrainShader("terrain.vert", "terrain.tesc", "terrain.tese", "terrain.frag"),
    terrainShadowShader("terrain.vert", "terrain.tesc", "terrain.tese", "shadow.frag"),
    treeShader("tree.vert", "tree.frag"),
    treeShadowShader("tree.vert", "tree_shadow.frag") {
    terrainShadowShader.activate();
    terrainShadowShader.setBool("shadowPass", true);
    treeShadowShader.activate();
    treeShadowShader.setBool("shadowPass", true);
}

void Scene::render() {
    uploadFrameUniforms();
    vegetation.update(camera.getPosition(), settings.vegetation);

    // shadow depth pass
    shadowMap.begin();
    terrainShadowShader.activate();
    terrain.draw(terrainShadowShader, settings.terrain);
    treeShadowShader.activate();
    vegetation.draw(treeShadowShader);
    shadowMap.end();

    // normal render pass
    glClearColor(0.5, 0.5, 0.5, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    terrainShader.activate();
    glPolygonMode(GL_FRONT_AND_BACK, settings.wireframe ? GL_LINE : GL_FILL);
    terrain.draw(terrainShader, settings.terrain);
    treeShader.activate();
    vegetation.draw(treeShader);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

void Scene::regenerateTerrain() {
    terrain.regenerate(settings.terrain);
    // trees have to stand on the new terrain
    vegetation.placeTrees(settings.vegetation, terrain, settings.terrain);
}

void Scene::regenerateTrees() {
    vegetation.generateModels(settings.vegetation);
    vegetation.placeTrees(settings.vegetation, terrain, settings.terrain);
}

void Scene::uploadFrameUniforms() {
    const SunSettings& sun = settings.sun;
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
    uniforms.sunViewProjection = shadowMap.getViewProjection(camera.getPosition(), sunDirection, sun.shadowDistance);
    uniforms.cameraPosition = glm::vec4(camera.getPosition(), time);
    uniforms.sunDirection = glm::vec4(sunDirection, sun.shadowDistance);
    uniforms.sunColor = glm::vec4(sun.color, sun.ambient);
    frameUniforms.upload(uniforms);
}

core::Camera& Scene::getCamera() {
    return camera;
}

SceneSettings& Scene::getSettings() {
    return settings;
}

}
