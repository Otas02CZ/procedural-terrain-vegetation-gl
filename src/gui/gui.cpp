// FILE: gui.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Content of the gui, fps overlay and settings menu.
//       ImGui setup and its frame are handled by App.

#include "gui.hpp"

namespace gui {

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

// frequencies are small, logarithmic slider is more precise near zero
static void sliderFrequency(const char* label, float& value, float min, float max) {
    ImGui::SliderFloat(label, &value, min, max, "%.4f", ImGuiSliderFlags_Logarithmic);
}

void Gui::drawOverlay() const {
    // only text
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs
        | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoFocusOnAppearing;

    ImGui::SetNextWindowPos(ImVec2(10.0f, 10.0f));
    ImGui::SetNextWindowBgAlpha(0.4f);
    ImGui::Begin("Overlay", nullptr, flags);
    ImGui::Text("%.0f fps", ImGui::GetIO().Framerate);
    ImGui::End();
}

void Gui::drawMenu(scene::Scene& scene) const {
    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    // centered each time it is opened
    ImGui::SetNextWindowPos(viewport->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    // fits to smaller windows, 0 is automatic height
    ImGui::SetNextWindowSize(ImVec2(glm::min(MENU_WIDTH, viewport->WorkSize.x), 0.0f));

    ImGui::Begin("Settings", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
    if (ImGui::BeginTable("Columns", 3, ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_BordersInnerV)) {
        // relative widths, terrain has two columns inside
        ImGui::TableSetupColumn("Scene", ImGuiTableColumnFlags_WidthStretch, 1.0f);
        ImGui::TableSetupColumn("Terrain", ImGuiTableColumnFlags_WidthStretch, 2.0f);
        ImGui::TableSetupColumn("Vegetation", ImGuiTableColumnFlags_WidthStretch, 1.0f);
        ImGui::TableHeadersRow();

        nextColumn();
        drawScene(scene.getSettings());
        nextColumn();
        drawTerrain(scene);
        nextColumn();
        drawVegetation(scene);
        ImGui::EndTable();
    }
    ImGui::End();
}

void Gui::drawScene(scene::SceneSettings& settings) const {
    scene::SunSettings& sun = settings.sun;
    ImGui::SeparatorText("Sun");
    ImGui::SliderFloat("Azimuth", &sun.azimuth, 0.0f, 360.0f, "%.0f deg");
    ImGui::SliderFloat("Elevation", &sun.elevation, 0.0f, 90.0f, "%.0f deg");

    ImGui::SeparatorText("Light");
    ImGui::ColorEdit3("Color", glm::value_ptr(sun.color));
    ImGui::SliderFloat("Ambient", &sun.ambient, 0.0f, 1.0f);

    ImGui::SeparatorText("Rendering");
    ImGui::SliderFloat("Shadow distance", &sun.shadowDistance, 50.0f, 2000.0f, "%.0f m");
    ImGui::Checkbox("Wireframe", &settings.wireframe);

    water::WaterSettings& water = settings.water;
    ImGui::SeparatorText("Water");
    ImGui::SliderFloat("Wave height", &water.waveHeight, 0.0f, 1.0f, "%.2f m");
    ImGui::SliderFloat("Wave length", &water.waveLength, 1.0f, 30.0f, "%.1f m");
    ImGui::SliderFloat("Wave speed", &water.waveSpeed, 0.0f, 3.0f, "%.1fx");
    ImGui::SliderFloat("Water detail", &water.detail, 10.0f, 150.0f, "%.0f");
}

void Gui::drawTerrain(scene::Scene& scene) const {
    if (!ImGui::BeginTable("TerrainColumns", 2, ImGuiTableFlags_SizingStretchSame)) {
        return;
    }

    nextColumn();
    terrain::TerrainSettings& terrain = scene.getSettings().terrain;
    ImGui::SeparatorText("General");
    ImGui::InputInt("Seed", &terrain.seed);
    comboMeters("World size", terrain.worldSize, {512.0f, 1024.0f, 2048.0f, 4096.0f});
    comboMeters("Spacing", terrain.spacing, {0.25f, 0.5f, 1.0f, 2.0f, 4.0f});
    ImGui::Text("Do not use 4096 with 0.25 spacing!");
    ImGui::SliderFloat("Max height", &terrain.maxHeight, 10.0f, 300.0f, "%.0f m");
    sliderFrequency("Age frequency", terrain.ageFrequency, 0.001f, 0.02f);
    if (ImGui::Button("Regenerate terrain")) {
        scene.regenerateTerrain();
    }

    terrain::LakeSettings& lakes = terrain.lakes;
    ImGui::SeparatorText("Lakes");
    ImGui::SliderFloat("Min area", &lakes.minArea, 10.0f, 5000.0f, "%.0f m2", ImGuiSliderFlags_Logarithmic);
    ImGui::SliderFloat("Max area", &lakes.maxArea, 1000.0f, 1000000.0f, "%.0f m2", ImGuiSliderFlags_Logarithmic);
    if (ImGui::Button("Regenerate lakes")) {
        scene.regenerateLakes();
    }

    terrain::MaterialSettings& material = terrain.material;
    ImGui::SeparatorText("Rendering");
    ImGui::SliderFloat("Detail", &terrain.detail, 10.0f, 100.0f, "%.0f");
    ImGui::SliderFloat("Rock slope low", &material.slopeLow, 0.0f, 90.0f, "%.0f deg");
    ImGui::SliderFloat("Rock slope high", &material.slopeHigh, 0.0f, 90.0f, "%.0f deg");
    ImGui::SliderFloat("Forest age low", &material.ageLow, 0.0f, 1.0f);
    ImGui::SliderFloat("Forest age high", &material.ageHigh, 0.0f, 1.0f);
    ImGui::SliderFloat("Ground tile", &material.groundScale, 0.5f, 20.0f, "%.1f m");
    ImGui::SliderFloat("Rock tile", &material.rockScale, 0.5f, 20.0f, "%.1f m");

    terrain::NoiseSettings& noise = terrain.noise;
    nextColumn();
    ImGui::SeparatorText("Noise");
    sliderFrequency("Base frequency", noise.baseFrequency, 0.0002f, 0.012f);
    sliderFrequency("Hill frequency", noise.hillFrequency, 0.0002f, 0.015f);
    sliderFrequency("Ridge frequency", noise.ridgeFrequency, 0.0002f, 0.012f);
    ImGui::SliderFloat("Mountain mask low", &noise.maskLow, 0.0f, 1.0f);
    ImGui::SliderFloat("Mountain mask high", &noise.maskHigh, 0.0f, 1.0f);
    ImGui::SliderFloat("Base weight", &noise.baseWeight, 0.0f, 1.0f);
    ImGui::SliderFloat("Hill weight", &noise.hillWeight, 0.0f, 1.0f);
    ImGui::SliderFloat("Ridge weight", &noise.ridgeWeight, 0.0f, 1.0f);

    terrain::ErosionSettings& erosion = terrain.erosion;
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

    ImGui::EndTable();
}

void Gui::drawVegetation(scene::Scene& scene) const {
    vegetation::VegetationSettings& vegetation = scene.getSettings().vegetation;
    ImGui::SeparatorText("Models");
    ImGui::InputInt("Seed", &vegetation.seed);
    // at least a single model
    ImGui::SliderInt("Models per config", &vegetation.modelsPerConfig, 1, 8, "%d", ImGuiSliderFlags_AlwaysClamp);
    if (ImGui::Button("Regenerate vegetation")) {
        scene.regenerateVegetation();
    }

    ImGui::SeparatorText("Placement");
    ImGui::SliderFloat("Density", &vegetation.density, 0.0f, 1.0f);
    sliderFrequency("Density frequency", vegetation.densityFrequency, 0.001f, 0.05f);
    ImGui::SliderFloat("Max slope", &vegetation.maxSlope, 0.0f, 90.0f, "%.0f deg");
    ImGui::SliderFloat("Conifer height low", &vegetation.coniferLow, 0.0f, 300.0f, "%.0f m");
    ImGui::SliderFloat("Conifer height high", &vegetation.coniferHigh, 0.0f, 300.0f, "%.0f m");
    ImGui::SliderFloat("Grass density", &vegetation.grassDensity, 0.0f, 1.0f);

    ImGui::SeparatorText("Rendering");
    ImGui::SliderFloat("LOD distance", &vegetation.lodDistance, 0.1f, 4.0f, "%.1fx");
    ImGui::SliderFloat("Grass distance", &vegetation.grassDistance, 10.0f, 500.0f, "%.1f");
}

void Gui::nextColumn() const {
    ImGui::TableNextColumn();
    // negative is distance from the right side, restored at the end of the table
    ImGui::PushItemWidth(-LABEL_WIDTH);
}

}
