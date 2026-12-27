// shared uniform buffer in all shaders
// injected to all shaders
layout(std140, binding = 0) uniform FrameUniforms {
    mat4 view;
    mat4 projection;
    mat4 viewProjection;
    vec4 cameraPosition; // w, time in seconds
    vec4 sunDirection; // points towards the sun
    vec4 sunColor; // w, ambient strength
} frame;
