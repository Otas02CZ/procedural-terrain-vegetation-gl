
#version 450 core

in vec3 worldPosition;
in vec3 worldNormal;

layout(location = 0) out vec4 FragColor;

uniform vec3 lightPosition;
uniform vec3 lightColor;
uniform float ambientStrength;

void main() {
    vec3 terrainColor = vec3(0.27, 0.19, 0.11);

    vec3 normal = normalize(worldNormal);
    vec3 light = normalize(lightPosition - worldPosition);

    float diffuseStrength = max(dot(normal, light), 0.0);

    vec3 ambient = ambientStrength * lightColor;
    vec3 diffuse = diffuseStrength * lightColor;

    vec3 result = (ambient + diffuse) * terrainColor;
    FragColor = vec4(result, 1.0);
}
