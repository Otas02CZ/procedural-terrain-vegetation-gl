// FILE: frame_uniforms.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Shared uniforms for all shaders. Single update each frame.

#pragma once

#include <glad/gl.h>
#include <glm/glm.hpp>

namespace rendering {

// only mat4, vec4, using std140 alignment
struct FrameUniforms {
    glm::mat4 view;
    glm::mat4 projection;
    glm::mat4 viewProjection;
    glm::mat4 sunViewProjection; // shadow map projection
    glm::vec4 cameraPosition; // w, time in seconds
    glm::vec4 sunDirection; // points towards the sun, w is shadow distance
    glm::vec4 sunColor; // w, ambient strength
};

class FrameUniformBuffer {
    public:
        FrameUniformBuffer();
        ~FrameUniformBuffer();
        FrameUniformBuffer(const FrameUniformBuffer&) = delete;
        FrameUniformBuffer& operator=(const FrameUniformBuffer&) = delete;

        void upload(const FrameUniforms& uniforms);

    private:
        // binding in common.glsl
        static constexpr GLuint BINDING = 0;

        GLuint id;
};

}
