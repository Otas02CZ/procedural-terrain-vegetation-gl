// FILE: camera.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Camera handling, user input, movement.

#include "camera.hpp"

namespace camera {

Camera::Camera(glm::vec3 position, float pitch, float yaw, float fov, int width, int height) {
    this->position = position;
    this->pitch = pitch;
    this->yaw = yaw;
    this->fov = fov;
    this->windowWidth = width;
    this->windowHeight = height;

    cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
    cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
    projection = glm::perspective(glm::radians(fov), (float)(width) / height, NEAR_PLANE, FAR_PLANE);
    cameraUpdate();
}

void Camera::processKeyboard(float delta) {
    float moveScaling = 1.0f;
    bool cameraChange = false;
    float cameraSpeed = speed * delta;

    const bool* keys = SDL_GetKeyboardState(nullptr);
    if (keys[SDL_SCANCODE_LSHIFT]) {
        moveScaling = 4;
    }
    if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP]) {
        position += moveScaling * cameraSpeed * cameraFront;
        cameraChange = true;
    }
    if (keys[SDL_SCANCODE_Q]) {
        position -= moveScaling * cameraSpeed * cameraUp;
        cameraChange = true;
    }
    if (keys[SDL_SCANCODE_E]) {
        position += moveScaling * cameraSpeed * cameraUp;
        cameraChange = true;
    }
    if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN]) {
        position -= moveScaling * cameraSpeed * cameraFront;
        cameraChange = true;
    }
    if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT]) {
        position -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed * moveScaling;
        cameraChange = true;
    }
    if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) {
        position += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed * moveScaling;
        cameraChange = true;
    }

    if (cameraChange) {
        cameraUpdate();
    }
}

void Camera::onWindowResized(int width, int height) {
    this->windowWidth = width;
    this->windowHeight = height;
    projection = glm::perspective(glm::radians(fov), (float)(width) / height, NEAR_PLANE, FAR_PLANE);
    cameraUpdate();
}

void Camera::onMouseMotion(SDL_Event event) {
    yaw += event.motion.xrel * sensitivity;
    pitch -= event.motion.yrel * sensitivity;
    // look straight up or down makes front and up vectors parallel
    pitch = glm::clamp(pitch, -MAX_PITCH, MAX_PITCH);
    cameraUpdate();
}

void Camera::cameraUpdate() {
    glm::vec3 cameraDirection;
    cameraDirection.x = glm::cos(glm::radians(yaw)) * glm::cos(glm::radians(pitch));
    cameraDirection.y = glm::sin(glm::radians(pitch));
    cameraDirection.z = glm::sin(glm::radians(yaw)) * glm::cos(glm::radians(pitch));
    cameraFront = glm::normalize(cameraDirection);
    view = glm::lookAt(position, position + cameraFront, cameraUp);
    viewProjection = projection * view;
}

glm::vec3 Camera::getPosition() const {
    return position;
}

glm::mat4 Camera::getViewMatrix() const {
    return view;
}

glm::mat4 Camera::getProjectionMatrix() const {
    return projection;
}

glm::mat4 Camera::getViewProjectionMatrix() const {
    return viewProjection;
}

}
