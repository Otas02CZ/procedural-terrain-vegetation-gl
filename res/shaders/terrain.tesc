layout(vertices = 4) out;

in vec3 vPosition[];
out vec3 tcPosition[];

uniform float detail;

// depends only on the edge, neighbor patches have to match
float edgeLevel(vec3 a, vec3 b) {
    float dist = distance(frame.cameraPosition.xyz, (a + b) * 0.5);
    return clamp(distance(a, b) * detail / max(dist, 0.001), 1.0, 64.0);
}

void main() {
    tcPosition[gl_InvocationID] = vPosition[gl_InvocationID];

    if (gl_InvocationID == 0) {
        gl_TessLevelOuter[0] = edgeLevel(vPosition[3], vPosition[0]);
        gl_TessLevelOuter[1] = edgeLevel(vPosition[0], vPosition[1]);
        gl_TessLevelOuter[2] = edgeLevel(vPosition[1], vPosition[2]);
        gl_TessLevelOuter[3] = edgeLevel(vPosition[2], vPosition[3]);

        gl_TessLevelInner[0] = max(gl_TessLevelOuter[1], gl_TessLevelOuter[3]);
        gl_TessLevelInner[1] = max(gl_TessLevelOuter[0], gl_TessLevelOuter[2]);
    }
}
