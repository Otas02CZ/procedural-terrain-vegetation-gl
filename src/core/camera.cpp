

#include "camera.hpp"

using namespace std;
using namespace glm;

namespace camera {

Camera::Camera(vec3 position, float pitch, float yaw, float fov, int width, int height) {
    this->position = position;
    this->pitch = pitch;
    this->yaw = yaw;
    this->fov = fov;
    this->windowWidth = width;
    this->windowHeight = height;

    cameraFront = vec3(0.0f, 0.0f, -1.0f);
    cameraUp = vec3(0.0f, 1.0f,  0.0f);
    projection = perspective(radians(fov), (float)(width) / height, 0.1f, 500.0f);
    cameraUpdate();
}

void Camera::processKeyboard(float delta) {
    float moveScaling = 1.0f;
    bool cameraChange = false;
    float cameraSpeed = 1 * delta;

    const bool* keys = SDL_GetKeyboardState(nullptr);
    if (keys[SDL_SCANCODE_LSHIFT]) {
        moveScaling = 4;
    }
    if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP]) {
        position += moveScaling * cameraSpeed * cameraFront; cameraChange = true;
    }
    if (keys[SDL_SCANCODE_Q]) {
        position -= moveScaling * cameraSpeed * cameraUp; cameraChange = true;
    }
    if (keys[SDL_SCANCODE_E]) {
        position += moveScaling * cameraSpeed * cameraUp; cameraChange = true;
    }
    if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN]) {
        position -= moveScaling * cameraSpeed * cameraFront; cameraChange = true;
    }
    if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT]) {
        position -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed * moveScaling; cameraChange = true;
    }
    if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) {
        position += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed * moveScaling; cameraChange = true;
    }

    if (cameraChange) {
        cameraUpdate();
    }
}

void Camera::onWindowResized(int width, int height) {
    this->windowWidth = width;
    this->windowHeight = height;
    projection = perspective(radians(fov), (float)(width) / height, 0.1f, 500.0f);
}

void Camera::onMouseMotion(SDL_Event event) {
    yaw += event.motion.xrel * sensitivity;
    pitch -= event.motion.yrel * sensitivity;
    cameraUpdate();
}

void Camera::cameraUpdate() {
    vec3 cameraDirection;
    cameraDirection.x = cos(radians(yaw)) * cos(radians(pitch));
    cameraDirection.y = sin(radians(pitch));
    cameraDirection.z = sin(radians(yaw)) * cos(radians(pitch));
    cameraFront = normalize(cameraDirection);
    view = lookAt(position, position + cameraFront, cameraUp);
    viewProjection = projection * view;
}

vec3 Camera::getPosition() {
    return position;
}

mat4 Camera::getViewProjectionMatrix() {
    return viewProjection;
}

}
