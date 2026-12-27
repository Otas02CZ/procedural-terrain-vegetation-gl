// FILE: frame_uniforms.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Shared uniforms for all shaders. Single update each frame.

#include "frame_uniforms.hpp"

namespace rendering {

FrameUniformBuffer::FrameUniformBuffer() {
    glCreateBuffers(1, &id);
    glNamedBufferStorage(id, sizeof(FrameUniforms), nullptr, GL_DYNAMIC_STORAGE_BIT);
    glBindBufferBase(GL_UNIFORM_BUFFER, BINDING, id);
}

FrameUniformBuffer::~FrameUniformBuffer() {
    glDeleteBuffers(1, &id);
}

void FrameUniformBuffer::upload(const FrameUniforms& uniforms) {
    glNamedBufferSubData(id, 0, sizeof(FrameUniforms), &uniforms);
}

}
