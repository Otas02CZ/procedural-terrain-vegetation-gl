in vec3 worldPosition;
in vec3 worldNormal;
in vec3 uv;
in float brightness;
in float translucency;
in vec3 tint;

layout(location = 0) out vec4 FragColor;

uniform sampler2DArray treeMaps; // albedo, opacity

void main() {
    vec4 color = texture(treeMaps, uv);

    // cut out the space between leaves
    // increased opacity, distant trees would loose leaves
    float mip = max(textureQueryLod(treeMaps, uv.xy).x, 0.0);
    if (color.a * (1.0 + 0.3 * mip) < 0.4) {
        discard;
    }

    vec3 normal = normalize(worldNormal);
    float sunAngle = dot(normal, frame.sunDirection.xyz);

    // front side, and weaker light passing through leaves from behind
    float diffuseStrength = max(sunAngle, 0.0) + 0.35 * translucency * max(-sunAngle, 0.0);
    diffuseStrength *= sunShadow(worldPosition) * mix(0.6, 1.0, brightness);
    // more light from the sky above, less inside the crown
    float ambientStrength = frame.sunColor.w * brightness * (1.2 + 0.6 * normal.y);

    // only leaves are tinted
    vec3 albedo = color.rgb * mix(vec3(1.0), tint, translucency);
    // only direct light is colored by the atmosphere
    vec3 light = ambientStrength * frame.sunColor.rgb + diffuseStrength * sunLight();
    vec3 result = light * albedo;
    result = addFog(result, worldPosition);
    // with gamma correction
    FragColor = vec4(pow(result, vec3(1.0 / 2.2)), 1.0);
}
