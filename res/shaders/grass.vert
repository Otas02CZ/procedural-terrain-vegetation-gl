// one tuft
layout(location = 0) in vec3 grassPosition;
layout(location = 1) in vec2 grassSlope;
layout(location = 2) in float grassScale;
layout(location = 3) in float grassRotation;

out vec3 worldPosition;
out vec3 worldNormal;
out vec2 uv;

uniform float grassDistance;

uniform bool shadowPass;

const vec2 SIZE = vec2(0.9, 1.75); // meters, stretched
const vec2 corners[6] = vec2[](
    vec2(0, 0), vec2(1, 0), vec2(1, 1),
    vec2(0, 0), vec2(1, 1), vec2(0, 1));

void main() {
    // two planes with 6 vertices each
    uv = corners[gl_VertexID % 6];
    float angle = grassRotation + radians(90.0) * (gl_VertexID / 6);

    // shrinks to nothing at the end of the distance
    float relative = distance(grassPosition, frame.cameraPosition.xyz) / grassDistance;
    vec2 size = SIZE * grassScale * (1.0 - smoothstep(0.7, 1.0, relative));

    vec2 side = vec2(cos(angle), sin(angle)) * (uv.x - 0.5) * size.x;
    // bottom edge follows the ground
    float height = uv.y * size.y + dot(grassSlope, side);

    worldPosition = grassPosition + vec3(side.x, height, side.y);
    worldNormal = normalize(vec3(-grassSlope.x, 1.0, -grassSlope.y));

    mat4 viewProjection = shadowPass ? frame.sunViewProjection : frame.viewProjection;
    gl_Position = viewProjection * vec4(worldPosition, 1.0);
}
