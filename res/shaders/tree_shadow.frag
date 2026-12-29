// depth only, auto
in vec3 uv;

uniform sampler2DArray treeMaps; // albedo, opacity

void main() {
    // light passes between leaves
    if (texture(treeMaps, uv).a < 0.3) {
        discard;
    }
}
