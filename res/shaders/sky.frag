in vec3 viewRay;

layout(location = 0) out vec4 FragColor;

void main() {
    vec3 direction = normalize(viewRay);
    vec3 color = skyColor(direction);

    // sun disc with a soft edge, radius about 1 degree, larger than the real one
    // cosine of the angle to the sun, 1 in its center
    float sunAngle = dot(direction, frame.sunDirection.xyz);
    float disc = smoothstep(cos(radians(1.1)), cos(radians(0.9)), sunAngle);
    color = min(color + disc * sunLight(), 1.0);

    // gamma correction
    FragColor = vec4(pow(color, vec3(1.0 / 2.2)), 1.0);
}
