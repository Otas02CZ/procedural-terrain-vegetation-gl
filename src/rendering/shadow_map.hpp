// FILE: shadow_map.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Manages shadow map creation depth stage and upload.

#pragma once

#include <stdexcept>

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace rendering {

class ShadowMap {
    public:
        ShadowMap();
        ~ShadowMap();
        ShadowMap(const ShadowMap&) = delete;
        ShadowMap& operator=(const ShadowMap&) = delete;

        // distance around center
        glm::mat4 getViewProjection(const glm::vec3& center, const glm::vec3& sunDirection, float distance) const;

        // all drawn in between casts shadows
        void begin();
        void end();
    
    private:
        static constexpr int SIZE = 4096;
        // shadow map binding
        static constexpr GLuint UNIT = 4;

        GLuint texture = 0;
        GLuint framebuffer = 0;
        // for restoration
        GLint viewport[4];
};

}
