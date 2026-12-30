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

// water waves, used by both water.tese and water.frag
uniform sampler2D waveMap; // repeating noise, r is height, gb its slope
uniform float waveHeight; // meters, from trough to crest
uniform float waveLength; // meters
uniform float waveSpeed;

// 0 at the shore, 1 in deeper water
// waves there would uncover the edge of the water
float waveStrength(float depth) {
    return smoothstep(0.0, 4.0 * waveHeight + 0.001, depth);
}

// one moving copy of the wave texture, x is height, yz its slope along world x and z
// angle in radians, size of the texture in meters, speed in meters per second
vec3 waveLayer(vec2 position, vec2 dx, vec2 dy, float angle, float size, float speed) {
    // world to texture, texture is turned by the angle and moves along its own x axis
    mat2 rotation = mat2(cos(angle), -sin(angle), sin(angle), cos(angle));
    vec2 uv = rotation * position / size;
    uv.x -= speed * waveSpeed * frame.cameraPosition.w / size;

    // mipmap
    vec3 wave = textureGrad(waveMap, uv, rotation * dx / size, rotation * dy / size).rgb;
    // slope is per whole texture, to meters and back to world directions
    // get opposite rotation
    return vec3(wave.x, transpose(rotation) * wave.yz / size);
}

// sum of three layers, x is height in meters, yz its slope along world x and z
// dx and dy are distances to the next vertices or pixels in meters
// different directions change shape of the waves, one layer would only slide
// different sizes hide that the texture repeats
vec3 waterWaves(vec2 position, vec2 dx, vec2 dy) {
    vec3 large = waveLayer(position, dx, dy, 0.6, 8.0 * waveLength, 1.3);
    vec3 medium = waveLayer(position, dx, dy, 1.5, 6.1 * waveLength, 1.0);
    vec3 small = waveLayer(position, dx, dy, -0.4, 2.7 * waveLength, 0.6);
    // sum of squared weights is about 1, result has the same height as one layer
    return waveHeight * (0.7 * large + 0.6 * medium + 0.35 * small);
}

// how much light is scattered on the way straight up through the atmosphere
const vec3 AIR = vec3(0.046, 0.108, 0.265); // small molecules, blue the most
const float HAZE = 0.008; // dust and water drops, all colors the same

// amount of air in a direction, height is its y
// 1 straight up, about 30 at the horizon, where the way through the atmosphere is the longest
float airAmount(float height) {
    return 1.0 / (max(height, 0.0) + 0.03);
}

// color of the sun light after it passes the atmosphere
// low sun passes more air and loses its blue part, so it gets warmer
vec3 sunLight() {
    // reduced, full amount of air would make the low sun too dark and orange
    float air = 0.4 * airAmount(frame.sunDirection.y);
    return frame.sunColor.rgb * exp(-(AIR + HAZE) * air);
}

// color of the sky without the sun disc, direction from the camera, normalized
vec3 skyColor(vec3 direction) {
    // cosine of the angle to the sun, 1 when looking into it
    float sunAngle = dot(direction, frame.sunDirection.xyz);

    // how much light bounces towards the camera at this angle
    // air scatters almost evenly to all sides (rayleigh)
    float airPhase = 0.06 * (1.0 + sunAngle * sunAngle);
    // haze scatters mostly forward, creates the glow around the sun (mie)
    const float G = 0.9; // closer to 1, smaller and stronger glow
    float hazePhase = 0.08 * (1.0 - G * G) / pow(1.0 + G * G - 2.0 * G * sunAngle, 1.5);

    // mix of both by their amounts
    vec3 scattered = (AIR * airPhase + HAZE * hazePhase) / (AIR + HAZE);
    // blue above, near the horizon there is enough air to scatter all colors, so it is white
    scattered *= 1.0 - exp(-(AIR + HAZE) * airAmount(direction.y));

    // brightness of the sky, compressed to 0 - 1 without a hard edge around the sun
    const float EXPOSURE = 15.0;
    return 1.0 - exp(-EXPOSURE * sunLight() * scattered);
}

// distant objects fade into the sky behind them
// linear color, must be used before gamma correction
vec3 addFog(vec3 color, vec3 position) {
    const float DENSITY = 0.0003; // per meter
    vec3 ray = position - frame.cameraPosition.xyz;
    float amount = 1.0 - exp(-DENSITY * length(ray));
    return mix(color, skyColor(normalize(ray)), amount);
}
