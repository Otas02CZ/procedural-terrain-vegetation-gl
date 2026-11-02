
#version 450 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;

out vec3 worldPosition;
out vec3 worldNormal;

uniform mat4 mvp;
uniform mat4 model;
uniform mat3 normalMatrix;

void main() {
    worldPosition = vec3(model * vec4(aPosition, 1.0));
    worldNormal = normalMatrix * aNormal;

    gl_Position = mvp * vec4(aPosition, 1.0);
}
