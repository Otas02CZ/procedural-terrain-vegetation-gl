// depth only, auto
in vec2 uv;

uniform sampler2DArray grassMap; // albedo, opacity

void main() {
    // light passes in grass
    if (texture(grassMap, vec3(uv, 0.0)).a < 0.3) {
        discard;
    }
}
