// FILE: sky.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Sky background, one triangle over the whole screen.

#include "rendering/sky.hpp"

namespace rendering {

Sky::Sky() : shader("sky.vert", "sky.frag") {
    glCreateVertexArrays(1, &vao);
}

Sky::~Sky() {
    glDeleteVertexArrays(1, &vao);
}

void Sky::draw() {
    // no depth, all else covers the sky
    glDisable(GL_DEPTH_TEST);
    shader.activate();
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glEnable(GL_DEPTH_TEST);
}

}
