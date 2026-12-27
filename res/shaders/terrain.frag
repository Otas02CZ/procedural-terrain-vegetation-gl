in vec3 worldPosition;
in vec3 worldNormal;

layout(location = 0) out vec4 FragColor;

void main() {
    vec3 terrainColor = vec3(0.27, 0.19, 0.11);

    vec3 normal = normalize(worldNormal);
    float diffuseStrength = max(dot(normal, frame.sunDirection.xyz), 0.0);

    vec3 ambient = frame.sunColor.w * frame.sunColor.rgb;
    vec3 diffuse = diffuseStrength * frame.sunColor.rgb;

    vec3 result = (ambient + diffuse) * terrainColor;
    FragColor = vec4(result, 1.0);
}
