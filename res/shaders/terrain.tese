layout(quads, fractional_even_spacing, cw) in;

in vec3 tcPosition[];

out vec3 worldPosition;
out vec2 terrainUv;

uniform sampler2D heightmap;
uniform float worldSize;
uniform bool shadowPass;

void main() {
    vec3 a = mix(tcPosition[0], tcPosition[1], gl_TessCoord.x);
    vec3 b = mix(tcPosition[3], tcPosition[2], gl_TessCoord.x);
    vec3 position = mix(a, b, gl_TessCoord.y);

    terrainUv = position.xz / worldSize + 0.5;
    position.y = textureLod(heightmap, heightmapUv(heightmap, terrainUv), 0.0).r;

    worldPosition = position;
    mat4 viewProjection = shadowPass ? frame.sunViewProjection : frame.viewProjection;
    gl_Position = viewProjection * vec4(position, 1.0);
}
