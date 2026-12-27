layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;

out vec3 worldPosition;
out vec3 worldNormal;

uniform mat4 model;

void main() {
    vec4 position = model * vec4(aPosition, 1.0);
    worldPosition = position.xyz;
    worldNormal = mat3(model) * aNormal;

    gl_Position = frame.viewProjection * position;
}
