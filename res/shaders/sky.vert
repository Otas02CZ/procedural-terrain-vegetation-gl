// one large triangle that covers the whole screen
out vec3 viewRay; // direction from the camera through the pixel, in the world

void main() {
    // corners (-1, -1), (3, -1), (-1, 3),
    vec2 position = vec2(gl_VertexID % 2, gl_VertexID / 2) * 4.0 - 1.0;
    gl_Position = vec4(position, 0.0, 1.0);

    // reversed projection, from the screen back to camera space
    vec4 viewPosition = inverse(frame.projection) * vec4(position, 1.0, 1.0);
    // from camera space to the world, only rotation, sky does not move with the camera
    // transpose of a rotation is its inverse
    viewRay = transpose(mat3(frame.view)) * (viewPosition.xyz / viewPosition.w);
}
