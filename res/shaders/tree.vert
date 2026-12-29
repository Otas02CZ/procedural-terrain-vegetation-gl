// mesh
layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec3 aUv;
layout(location = 3) in float aBrightness;
layout(location = 4) in float aTranslucency;
// instance
layout(location = 5) in vec3 treePosition;
layout(location = 6) in float treeScale;
layout(location = 7) in float treeRotation;

out vec3 worldPosition;
out vec3 worldNormal;
out vec3 uv; // z, texture layer
out float brightness; // darker inside the crown
out float translucency; // 1 twigs, 0 bark
out vec3 tint;

uniform bool shadowPass;

void main() {
    // around y axis
    float s = sin(treeRotation);
    float c = cos(treeRotation);
    mat3 rotation = mat3(
        c, 0.0, -s,
        0.0, 1.0, 0.0,
        s, 0.0, c);

    worldPosition = rotation * aPosition * treeScale + treePosition;
    worldNormal = rotation * aNormal;
    uv = aUv;
    brightness = aBrightness;
    translucency = aTranslucency;

    // small color difference between trees, based on rotation
    float random = fract(treeRotation * 17.3);
    tint = mix(vec3(0.8, 0.9, 0.85), vec3(1.2, 1.1, 0.9), random);

    mat4 viewProjection = shadowPass ? frame.sunViewProjection : frame.viewProjection;
    gl_Position = viewProjection * vec4(worldPosition, 1.0);
}
