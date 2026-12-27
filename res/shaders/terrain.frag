in vec3 worldPosition;
in vec2 terrainUv;

layout(location = 0) out vec4 FragColor;

uniform sampler2D heightmap;
uniform float worldSize;

// normal from heightmap
vec3 terrainNormal() {
    vec2 size = vec2(textureSize(heightmap, 0));
    vec2 texel = 1.0 / size;
    vec2 uv = heightmapUv(heightmap, terrainUv);
    float spacing = worldSize / (size.x - 1.0);

    float left = texture(heightmap, uv - vec2(texel.x, 0.0)).r;
    float right = texture(heightmap, uv + vec2(texel.x, 0.0)).r;
    float back = texture(heightmap, uv - vec2(0.0, texel.y)).r;
    float front = texture(heightmap, uv + vec2(0.0, texel.y)).r;
    return normalize(vec3(left - right, 2.0 * spacing, back - front));
}

void main() {
    vec3 terrainColor = vec3(0.27, 0.19, 0.11);

    vec3 normal = terrainNormal();
    float diffuseStrength = max(dot(normal, frame.sunDirection.xyz), 0.0);

    vec3 ambient = frame.sunColor.w * frame.sunColor.rgb;
    vec3 diffuse = diffuseStrength * frame.sunColor.rgb;

    vec3 result = (ambient + diffuse) * terrainColor;
    FragColor = vec4(result, 1.0);
}
