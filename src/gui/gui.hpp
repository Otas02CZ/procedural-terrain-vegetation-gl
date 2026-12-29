// FILE: gui.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Content of the gui, fps overlay and settings menu.
//       ImGui setup and its frame are handled by App.

#pragma once

#include <cstdio>
#include <initializer_list>

#include <glm/gtc/type_ptr.hpp>
#include <imgui.h>

#include "scene/scene.hpp"
#include "scene/settings.hpp"

namespace gui {

class Gui {
    public:
        // current fps, top left corner
        void drawOverlay() const;
        // one large window, edits scene settings directly
        void drawMenu(scene::Scene& scene) const;

    private:
        // pixels
        static constexpr float MENU_WIDTH = 1400.0f;
        // space for text on the right side of sliders
        static constexpr float LABEL_WIDTH = 160.0f;

        // content of the menu columns, settings are in titled groups
        // Scene and Rendering groups apply immediately, others after regeneration
        void drawScene(scene::SceneSettings& settings) const;
        // split into two more columns
        void drawTerrain(scene::Scene& scene) const;
        void drawVegetation(scene::Scene& scene) const;

        // next column of the current table
        void nextColumn() const;
};

}
