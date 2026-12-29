// FILE: shadow_map.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Manages shadow map creation depth stage and upload.

#include "shadow_map.hpp"

namespace rendering {

ShadowMap::ShadowMap() {
    // create depth texture
    glCreateTextures(GL_TEXTURE_2D, 1, &texture);
    glTextureStorage2D(texture, 1, GL_DEPTH_COMPONENT32F, SIZE, SIZE);

    // compares depth when sampled, linear blend
    glTextureParameteri(texture, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
    glTextureParameteri(texture, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
    glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // lit outside map
    const float border[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glTextureParameteri(texture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTextureParameteri(texture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    glTextureParameterfv(texture, GL_TEXTURE_BORDER_COLOR, border);

    // depth only framebuffer, connect texture
    glCreateFramebuffers(1, &framebuffer);
    glNamedFramebufferTexture(framebuffer, GL_DEPTH_ATTACHMENT, texture, 0);
    glNamedFramebufferDrawBuffer(framebuffer, GL_NONE);
    glNamedFramebufferReadBuffer(framebuffer, GL_NONE);

    if (glCheckNamedFramebufferStatus(framebuffer, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        throw std::runtime_error("Failed to create shadow map framebuffer");
    }
}

ShadowMap::~ShadowMap() {
    glDeleteFramebuffers(1, &framebuffer);
    glDeleteTextures(1, &texture);
}

glm::mat4 ShadowMap::getViewProjection(const glm::vec3& center, const glm::vec3& sunDirection, float distance) const {
    // up must not be parallel with sun
    glm::vec3 up = glm::abs(sunDirection.y) > 0.99f ? glm::vec3(0.0f, 0.0f, 1.0f) : glm::vec3(0.0f, 1.0f, 0.0f);
    glm::mat4 view = glm::lookAt(glm::vec3(0.0f), -sunDirection, up);

    // move by whole texels, otherwise edge flicker
    glm::vec3 position = glm::vec3(view * glm::vec4(center, 1.0f));
    float texel = 2.0f * distance / SIZE;
    position.x = glm::floor(position.x / texel) * texel;
    position.y = glm::floor(position.y / texel) * texel;

    // view looks along -z
    glm::mat4 projection = glm::ortho(
        position.x - distance, position.x + distance,
        position.y - distance, position.y + distance,
        -position.z - distance, -position.z + distance);
    return projection * view;
}

void ShadowMap::begin() {
    // configure rendering into shadow map framebuffer
    glGetIntegerv(GL_VIEWPORT, viewport);
    glViewport(0, 0, SIZE, SIZE);
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
    glClear(GL_DEPTH_BUFFER_BIT);

    // bias, further from the sun on slopes
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(2.0f, 1.0f); // its offset
    // keep casters in front of the near plane
    glEnable(GL_DEPTH_CLAMP);
}

void ShadowMap::end() {
    // reset, restore
    glDisable(GL_POLYGON_OFFSET_FILL);
    glDisable(GL_DEPTH_CLAMP);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
    // bind shadow map
    glBindTextureUnit(UNIT, texture);
}

}
