// FILE: camera.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Camera handling, user input, movement.

#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <SDL3/SDL.h>

namespace camera {

class Camera {
    public:

        Camera(glm::vec3 position, float pitch, float yaw, float fov, int width, int height);

        void processKeyboard(float delta);
        void onWindowResized(int width, int height);
        void onMouseMotion(SDL_Event event);

        glm::vec3 getPosition() const;
        glm::mat4 getViewMatrix() const;
        glm::mat4 getProjectionMatrix() const;
        glm::mat4 getViewProjectionMatrix() const;

    private:
        // in meters
        static constexpr float NEAR_PLANE = 0.5f;
        static constexpr float FAR_PLANE = 2000.0f;
        static constexpr float MAX_PITCH = 89.0f;

        glm::vec3 position;
        float pitch;
        float yaw;
        float fov;
        int windowWidth;
        int windowHeight;
        float sensitivity = 0.02f;
        float speed = 20.0f;

        glm::vec3 cameraFront;
        glm::vec3 cameraUp;

        glm::mat4 view;
        glm::mat4 projection;
        glm::mat4 viewProjection;

        void cameraUpdate();
};

}
