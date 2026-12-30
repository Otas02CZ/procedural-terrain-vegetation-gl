// FILE: scene.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Manages rendered scene. Contains terrain, trees and grass.

#include "scene.hpp"

namespace scene {

Scene::Scene(int width, int height)
    : camera(glm::vec3(0.0f, 60.0f, 0.0f), 0.0f, -90.0f, 45.0f, width, height),
    terrain(settings.terrain),
    water(terrain),
    grass(settings.vegetation, terrain, settings.terrain),
    trees(settings.vegetation, terrain, settings.terrain),
    terrainShader("terrain.vert", "terrain.tesc", "terrain.tese", "terrain.frag"),
    terrainShadowShader("terrain.vert", "terrain.tesc", "terrain.tese", "shadow.frag"),
    waterShader("water.vert", "terrain.tesc", "water.tese", "water.frag"),
    treeShader("tree.vert", "tree.frag"),
    treeShadowShader("tree.vert", "tree_shadow.frag"),
    grassShader("grass.vert", "grass.frag"),
    grassShadowShader("grass.vert", "grass_shadow.frag") {
    terrainShadowShader.activate();
    terrainShadowShader.setBool("shadowPass", true);
    treeShadowShader.activate();
    treeShadowShader.setBool("shadowPass", true);
    grassShadowShader.activate();
    grassShadowShader.setBool("shadowPass", true);
}

void Scene::render() {
    uploadFrameUniforms();
    trees.update(camera.getPosition(), settings.vegetation);

    // shadow depth pass
    shadowMap.begin();
    terrainShadowShader.activate();
    terrain.draw(terrainShadowShader, settings.terrain);
    treeShadowShader.activate();
    trees.draw(treeShadowShader);
    grassShadowShader.activate();
    grass.draw(grassShadowShader, camera.getPosition(), settings.vegetation);
    shadowMap.end();

    // normal render pass
    glClearColor(0.5, 0.5, 0.5, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    terrainShader.activate();
    glPolygonMode(GL_FRONT_AND_BACK, settings.wireframe ? GL_LINE : GL_FILL);
    terrain.draw(terrainShader, settings.terrain);
    treeShader.activate();
    trees.draw(treeShader);
    grassShader.activate();
    grass.draw(grassShader, camera.getPosition(), settings.vegetation);
    // transparent, must be last
    waterShader.activate();
    water.draw(waterShader, settings.water);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

void Scene::regenerateTerrain() {
    terrain.regenerate(settings.terrain);
    placeOnTerrain();
}

void Scene::regenerateLakes() {
    terrain.regenerateLakes(settings.terrain.lakes);
    placeOnTerrain();
}

void Scene::placeOnTerrain() {
    water.generate(terrain);
    // vegetation has to stand on the new terrain and out of the water
    trees.placeTrees(settings.vegetation, terrain, settings.terrain);
    grass.place(settings.vegetation, terrain, settings.terrain);
}

void Scene::regenerateVegetation() {
    trees.generateModels(settings.vegetation);
    trees.placeTrees(settings.vegetation, terrain, settings.terrain);
    grass.place(settings.vegetation, terrain, settings.terrain);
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
