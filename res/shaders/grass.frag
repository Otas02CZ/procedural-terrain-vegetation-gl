in vec3 worldPosition;
in vec3 worldNormal;
in vec2 uv;

layout(location = 0) out vec4 FragColor;

uniform sampler2DArray grassMap; // albedo, opacity

void main() {
    vec4 color = texture(grassMap, vec3(uv, 0.0));
    // similar to trees
    float mip = max(textureQueryLod(grassMap, uv).x, 0.0);
    if (color.a * (1.0 + 0.3 * mip) < 0.4) {
        discard;
    }

    float shadow = sunShadow(worldPosition);
    float diffuse = max(dot(normalize(worldNormal), frame.sunDirection.xyz), 0.0) * shadow;
    // darker at the ground
    float brightness = mix(0.6, 1.0, uv.y);
    // only direct light is colored by the atmosphere
    vec3 light = frame.sunColor.w * frame.sunColor.rgb + diffuse * sunLight();
    vec3 result = light * brightness * color.rgb;
    result = addFog(result, worldPosition);
    // gamma correction
    FragColor = vec4(pow(result, vec3(1.0 / 2.2)), 1.0);
}
