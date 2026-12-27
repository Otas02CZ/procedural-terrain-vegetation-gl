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

// terrain uv (0, 1) to texture uv
// samples in texel centers
vec2 heightmapUv(sampler2D heightmap, vec2 uv) {
    vec2 size = vec2(textureSize(heightmap, 0));
    return (uv * (size - 1.0) + 0.5) / size;
}
