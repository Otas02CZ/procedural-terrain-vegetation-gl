layout(quads, fractional_even_spacing, cw) in;

in vec3 tcPosition[];

out vec3 worldPosition;

uniform sampler2D waterDepth;
uniform float worldSize;
uniform float detail;

// places new vertices inside of the tile and moves them up and down with waves
void main() {
    vec3 a = mix(tcPosition[0], tcPosition[1], gl_TessCoord.x);
    vec3 b = mix(tcPosition[3], tcPosition[2], gl_TessCoord.x);
    vec3 position = mix(a, b, gl_TessCoord.y);

    vec2 terrainUv = position.xz / worldSize + 0.5;
    float depth = textureLod(waterDepth, heightmapUv(waterDepth, terrainUv), 0.0).r;

    // approximate distance between vertices, similar to terrain
    float spacing = distance(position, frame.cameraPosition.xyz) / detail;
    vec3 wave = waterWaves(position.xz, vec2(spacing, 0.0), vec2(0.0, spacing));
    position.y += waveStrength(depth) * wave.x;

    worldPosition = position;
    gl_Position = frame.viewProjection * vec4(position, 1.0);
}
