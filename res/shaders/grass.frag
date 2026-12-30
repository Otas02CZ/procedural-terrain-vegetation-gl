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
    vec3 result = (frame.sunColor.w + diffuse) * brightness * frame.sunColor.rgb * color.rgb;
    // gamma correction
    FragColor = vec4(pow(result, vec3(1.0 / 2.2)), 1.0);
}
