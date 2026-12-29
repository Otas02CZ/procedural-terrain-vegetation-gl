// shared uniform buffer in all shaders
// injected to all shaders
layout(std140, binding = 0) uniform FrameUniforms {
    mat4 view;
    mat4 projection;
    mat4 viewProjection;
    mat4 sunViewProjection; // shadow map projection
    vec4 cameraPosition; // w, time in seconds
    vec4 sunDirection; // points towards the sun, w is shadow distance
    vec4 sunColor; // w, ambient strength
} frame;

layout(binding = 4) uniform sampler2DShadow shadowMap;

// terrain uv (0, 1) to texture uv
// samples in texel centers
vec2 heightmapUv(sampler2D heightmap, vec2 uv) {
    vec2 size = vec2(textureSize(heightmap, 0));
    return (uv * (size - 1.0) + 0.5) / size;
}

// 0 in shadow, 1 lit
float sunShadow(vec3 position) {
    float shadowDistance = frame.sunDirection.w;
    vec2 texel = 1.0 / vec2(textureSize(shadowMap, 0));

    vec4 clip = frame.sunViewProjection * vec4(position, 1.0);
    vec3 uvDepth = clip.xyz * 0.5 + 0.5;

    // pcf, average of 3x3 samples, soft edge
    float lit = 0.0;
    for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
            lit += texture(shadowMap, vec3(uvDepth.xy + vec2(x, y) * texel, uvDepth.z));
        }
    }
    lit /= 9.0;

    // fade out at end of map
    float fade = smoothstep(0.8, 1.0, distance(position, frame.cameraPosition.xyz) / shadowDistance);
    return mix(lit, 1.0, fade);
}
