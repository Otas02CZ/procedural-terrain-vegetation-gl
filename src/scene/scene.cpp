// FILE: scene.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Manages rendered scene. Contains terrain and trees.

#include "scene.hpp"

namespace scene {

// dropdown with fixed values in meters
static void comboMeters(const char* label, float& value, std::initializer_list<float> options) {
    char text[16];
    std::snprintf(text, sizeof(text), "%g m", value);

    if (ImGui::BeginCombo(label, text)) {
        for (float option : options) {
            std::snprintf(text, sizeof(text), "%g m", option);
            if (ImGui::Selectable(text, option == value)) {
                value = option;
            }
        }
        ImGui::EndCombo();
    }
}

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

void Scene::drawGui() {
    // start centered
    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Once, ImVec2(0.5f, 0.5f));
    ImGui::Begin("Scene", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

    ImGui::SeparatorText("Sun");
    ImGui::SliderFloat("Azimuth", &settings.sun.azimuth, 0.0f, 360.0f, "%.0f deg");
    ImGui::SliderFloat("Elevation", &settings.sun.elevation, 0.0f, 90.0f, "%.0f deg");
    ImGui::ColorEdit3("Color", glm::value_ptr(settings.sun.color));
    ImGui::SliderFloat("Ambient", &settings.sun.ambient, 0.0f, 1.0f);
    ImGui::SliderFloat("Shadow distance", &settings.sun.shadowDistance, 50.0f, 2000.0f, "%.0f m");

    ImGui::SeparatorText("Terrain");
    ImGui::InputInt("Seed", &settings.terrain.seed);
    ImGui::Text("Do not use 4096 with 0.25 spacing!");
    comboMeters("World size", settings.terrain.worldSize, {512.0f, 1024.0f, 2048.0f, 4096.0f});
    comboMeters("Spacing", settings.terrain.spacing, {0.25f, 0.5f, 1.0f, 2.0f, 4.0f});
    ImGui::SliderFloat("Max height", &settings.terrain.maxHeight, 10.0f, 300.0f, "%.0f m");

    terrain::NoiseSettings& noise = settings.terrain.noise;
    ImGui::SeparatorText("Noise");
    ImGui::SliderFloat("Base frequency", &noise.baseFrequency, 0.0002f, 0.012f, "%.4f", ImGuiSliderFlags_Logarithmic);
    ImGui::SliderFloat("Hill frequency", &noise.hillFrequency, 0.0002f, 0.015f, "%.4f", ImGuiSliderFlags_Logarithmic);
    ImGui::SliderFloat("Ridge frequency", &noise.ridgeFrequency, 0.0002f, 0.012f, "%.4f", ImGuiSliderFlags_Logarithmic);
    ImGui::SliderFloat("Mountain mask low", &noise.maskLow, 0.0f, 1.0f);
    ImGui::SliderFloat("Mountain mask high", &noise.maskHigh, 0.0f, 1.0f);
    ImGui::SliderFloat("Base weight", &noise.baseWeight, 0.0f, 1.0f);
    ImGui::SliderFloat("Hill weight", &noise.hillWeight, 0.0f, 1.0f);
    ImGui::SliderFloat("Ridge weight", &noise.ridgeWeight, 0.0f, 1.0f);

    terrain::ErosionSettings& erosion = settings.terrain.erosion;
    ImGui::SeparatorText("Erosion");
    ImGui::Checkbox("Enabled", &erosion.enabled);
    ImGui::SliderFloat("Droplets per position", &erosion.dropletsPerPosition, 0.0f, 4.0f);
    ImGui::SliderInt("Max steps", &erosion.maxSteps, 1, 64);
    ImGui::SliderInt("Radius", &erosion.radius, 1, 8);
    ImGui::SliderFloat("Inertia", &erosion.inertia, 0.0f, 0.95f);
    ImGui::SliderFloat("Capacity", &erosion.capacity, 0.0f, 4.0f);
    ImGui::SliderFloat("Min slope", &erosion.minSlope, 0.0f, 0.1f);
    ImGui::SliderFloat("Erosion rate", &erosion.erosionRate, 0.0f, 1.0f);
    ImGui::SliderFloat("Deposition rate", &erosion.depositionRate, 0.0f, 1.0f);
    ImGui::SliderFloat("Evaporation", &erosion.evaporation, 0.0f, 0.1f);
    ImGui::SliderFloat("Gravity", &erosion.gravity, 0.0f, 20.0f);

    ImGui::SeparatorText("Vegetation");
    ImGui::SliderFloat("Age frequency", &settings.terrain.ageFrequency, 0.001f, 0.02f, "%.4f", ImGuiSliderFlags_Logarithmic);

    if (ImGui::Button("Regenerate")) {
        terrain.regenerate(settings.terrain);
        // place trees
        vegetation.placeTrees(settings.vegetation, terrain, settings.terrain);
    }

    ImGui::SeparatorText("Rendering");
    ImGui::SliderFloat("Detail", &settings.terrain.detail, 10.0f, 100.0f, "%.0f");
    ImGui::Checkbox("Wireframe", &settings.wireframe);

    terrain::MaterialSettings& material = settings.terrain.material;
    ImGui::SliderFloat("Rock slope low", &material.slopeLow, 0.0f, 90.0f, "%.0f deg");
    ImGui::SliderFloat("Rock slope high", &material.slopeHigh, 0.0f, 90.0f, "%.0f deg");
    ImGui::SliderFloat("Forest age low", &material.ageLow, 0.0f, 1.0f);
    ImGui::SliderFloat("Forest age high", &material.ageHigh, 0.0f, 1.0f);
    ImGui::SliderFloat("Ground tile", &material.groundScale, 0.5f, 20.0f, "%.1f m");
    ImGui::SliderFloat("Rock tile", &material.rockScale, 0.5f, 20.0f, "%.1f m");

    ImGui::End();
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

}
