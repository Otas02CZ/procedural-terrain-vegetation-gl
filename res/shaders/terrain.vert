out vec3 vPosition;

uniform sampler2D heightmap;
uniform int patchCount;
uniform float worldSize;

const vec2 corners[4] = vec2[](vec2(0, 0), vec2(1, 0), vec2(1, 1), vec2(0, 1));

void main() {
    // one instance is one patch
    vec2 patchIndex = vec2(gl_InstanceID % patchCount, gl_InstanceID / patchCount);
    vec2 uv = (patchIndex + corners[gl_VertexID]) / patchCount;

    vec2 xz = (uv - 0.5) * worldSize;
    float height = textureLod(heightmap, heightmapUv(heightmap, uv), 0.0).r;
    vPosition = vec3(xz.x, height, xz.y);
}
