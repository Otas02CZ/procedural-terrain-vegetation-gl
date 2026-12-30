// FILE: sky.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Sky background, one triangle over the whole screen. Colors are calculated in common.glsl.

#pragma once

#include <glad/gl.h>

#include "rendering/shader.hpp"

namespace rendering {

class Sky {
    public:
        Sky();
        ~Sky();
        Sky(const Sky&) = delete;
        Sky& operator=(const Sky&) = delete;

        // must be drawn first, everything else covers it
        void draw();

    private:
        Shader shader;
        // empty, corners are created in the vertex shader
        GLuint vao = 0;
};

}
