in vec3 worldPosition;
in vec2 terrainUv;

layout(location = 0) out vec4 FragColor;

uniform sampler2D heightmap;
uniform sampler2D ageMap;
uniform sampler2DArray albedoMaps; // vec4 albedo, height
uniform sampler2DArray normalMaps; // vec3
uniform float worldSize;

// texture blending settings
uniform float slopeLow;
uniform float slopeHigh;
uniform float ageLow;
uniform float ageHigh;
uniform float groundScale;
uniform float rockScale;

// texture array layers
const int GRASS = 0;
const int FOREST = 1;
const int ROCK = 2;

// terrain material, properties grouped
struct Material {
    vec3 albedo;
    float height;
    vec3 normal; // world space
};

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

// 0 to 1
float ramp(float low, float high, float value) {
    return smoothstep(low, max(high, low + 0.001), value);
}

vec4 sampleAlbedo(vec2 uv, int layer) {
    vec4 near = texture(albedoMaps, vec3(uv, layer));
    vec4 far = texture(albedoMaps, vec3(uv * 0.23, layer));
    return mix(near, far, 0.5);
}

// tangent space, -1, 1
vec3 sampleNormal(vec2 uv, int layer) {
    return texture(normalMaps, vec3(uv, layer)).xyz * 2.0 - 1.0;
}

// projected from above, for flat areas
Material planarMaterial(int layer, float scale, vec3 normal) {
    vec2 uv = worldPosition.xz / scale;
    vec4 color = sampleAlbedo(uv, layer);

    vec3 detail = sampleNormal(uv, layer);
    detail = vec3(detail.xy + normal.xz, detail.z * normal.y);

    return Material(color.rgb, color.a, normalize(detail.xzy));
}

// projected along all axes, normal is weight, slope areas, rock
Material triplanarMaterial(int layer, float scale, vec3 normal) {
    // narrow overlapping projection
    vec3 weights = pow(abs(normal), vec3(4.0));
    weights /= weights.x + weights.y + weights.z;

    vec2 uvX = worldPosition.zy / scale; // along x
    vec2 uvY = worldPosition.xz / scale;
    vec2 uvZ = worldPosition.xy / scale;

    vec4 color = sampleAlbedo(uvX, layer) * weights.x
               + sampleAlbedo(uvY, layer) * weights.y
               + sampleAlbedo(uvZ, layer) * weights.z;
    
    vec3 detailX = sampleNormal(uvX, layer);
    vec3 detailY = sampleNormal(uvY, layer);
    vec3 detailZ = sampleNormal(uvZ, layer);
    detailX = vec3(detailX.xy + normal.zy, detailX.z * normal.x);
    detailY = vec3(detailY.xy + normal.xz, detailY.z * normal.y);
    detailZ = vec3(detailZ.xy + normal.xy, detailZ.z * normal.z);

    // back to world space
    vec3 detail = detailX.zyx * weights.x
                + detailY.xzy * weights.y
                + detailZ.xyz * weights.z;

    return Material(color.rgb, color.a, normalize(detail));
}

// higher parts dominate
Material blendMaterial(Material a, Material b, float amount) {
    // amount shifts the material heights
    const float softness = 0.2;
    float heightA = a.height + 1.0 - amount;
    float heightB = b.height + amount;

    float start = max(heightA, heightB) - softness;
    float weightA = max(heightA - start, 0.0);
    float weightB = max(heightB - start, 0.0);
    // forest
    float weight = weightB / (weightA + weightB);

    return Material(
        mix(a.albedo, b.albedo, weight),
        mix(a.height, b.height, weight),
        normalize(mix(a.normal, b.normal, weight)));
}

void main() {
    vec3 normal = terrainNormal();
    float slope = degrees(acos(clamp(normal.y, 0.0, 1.0)));
    float age = texture(ageMap, heightmapUv(ageMap, terrainUv)).r;

    // grass should stay even in forested areas
    float forestAmount = ramp(ageLow, ageHigh, age) * 0.8;
    float rockAmount = ramp(slopeLow, slopeHigh, slope);

    Material grass = planarMaterial(GRASS, groundScale, normal);
    Material forest = planarMaterial(FOREST, groundScale, normal);
    Material rock = triplanarMaterial(ROCK, rockScale, normal);

    Material ground = blendMaterial(grass, forest, forestAmount);
    Material material = blendMaterial(ground, rock, rockAmount);

    float diffuseStrength = max(dot(material.normal, frame.sunDirection.xyz), 0.0) * sunShadow(worldPosition);
    vec3 ambient = frame.sunColor.w * frame.sunColor.rgb;
    // only direct light is colored by the atmosphere
    vec3 diffuse = diffuseStrength * sunLight();

    vec3 result = (ambient + diffuse) * material.albedo;
    result = addFog(result, worldPosition);
    // with gamma correction
    FragColor = vec4(pow(result, vec3(1.0 / 2.2)), 1.0);
}
