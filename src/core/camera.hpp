#pragma once


using namespace std;

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <SDL3/SDL.h>

using namespace glm;

namespace camera {
    
    
class Camera {
    public:
        
        Camera(vec3 position, float pitch, float yaw, float fov, int width, int height);

        void processKeyboard(float delta);
        void onWindowResized(int width, int height);
        void onMouseMotion(SDL_Event event);

        vec3 getPosition();
        mat4 getViewProjectionMatrix();
    
    private:
        vec3 position;
        float pitch;
        float yaw;
        float fov;
        int windowWidth;
        int windowHeight;
        float sensitivity = 0.02f;

        vec3 cameraFront;
        vec3 cameraUp;

        mat4 view;
        mat4 projection;
        mat4 viewProjection;

        void cameraUpdate();
};

}
