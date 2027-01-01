in vec3 worldPosition;

layout(location = 0) out vec4 FragColor;

uniform sampler2D waterDepth;
uniform float worldSize;

// linear colors, before gamma correction
const vec3 SHALLOW_COLOR = vec3(0.10, 0.13, 0.08);
const vec3 DEEP_COLOR = vec3(0.015, 0.04, 0.05);

void main() {
    // tile is larger than the lake, keep only the part with water
    vec2 terrainUv = worldPosition.xz / worldSize + 0.5;
    float depth = texture(waterDepth, heightmapUv(waterDepth, terrainUv)).r;
    if (depth <= 0.0) {
        discard;
    }

    // normal from wave slopes, per pixel, so it is more detailed than the vertices
    // derivatives are distances to the next pixels in meters
    vec3 wave = waterWaves(worldPosition.xz, dFdx(worldPosition.xz), dFdy(worldPosition.xz));
    vec2 slope = waveStrength(depth) * wave.yz;
    vec3 normal = normalize(vec3(-slope.x, 1.0, -slope.y));

    vec3 sunDirection = frame.sunDirection.xyz;
    vec3 sunColor = sunLight(); // direct light, colored by the atmosphere
    vec3 viewDirection = normalize(frame.cameraPosition.xyz - worldPosition);
    float shadow = sunShadow(worldPosition);

    // color of the water itself, darker with depth
    float diffuse = max(dot(normal, sunDirection), 0.0) * shadow;
    vec3 color = mix(SHALLOW_COLOR, DEEP_COLOR, 1.0 - exp(-0.5 * depth));
    color *= frame.sunColor.w * frame.sunColor.rgb + diffuse * sunColor;

    // reflection of the sky, fresnel effect, schlick approx.
    float reflection = 0.02 + 0.98 * pow(1.0 - max(dot(normal, viewDirection), 0.0), 5.0);
    color = mix(color, skyColor(reflect(-viewDirection, normal)), reflection);

    // reflection of the sun, higher exponent makes it smaller and sharper
    vec3 halfway = normalize(viewDirection + sunDirection);
    color += pow(max(dot(normal, halfway), 0.0), 300.0) * shadow * sunColor;

    // clear at the shore, ground is not visible in depth
    // reflected light does not come through the water, always opaque
    float opacity = mix(1.0 - exp(-1.2 * depth), 1.0, reflection);
    color = addFog(color, worldPosition);
    // gamma correction
    FragColor = vec4(pow(color, vec3(1.0 / 2.2)), opacity);
}
