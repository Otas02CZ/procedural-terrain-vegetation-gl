// one instance is one tile
layout(location = 0) in vec2 tileCorner; // x and z, meters
layout(location = 1) in float tileLevel; // height of the water surface

out vec3 vPosition;

uniform float tileSize;

const vec2 corners[4] = vec2[](vec2(0, 0), vec2(1, 0), vec2(1, 1), vec2(0, 1));

// no vertex data, creates 4 corners of the tile
void main() {
    vec2 xz = tileCorner + corners[gl_VertexID] * tileSize;
    vPosition = vec3(xz.x, tileLevel, xz.y);
}
