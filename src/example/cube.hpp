#include <glad/gl.h>
#include <cstdint>
#include <cstddef>

struct Vertex {
    float position[3];
    float color[3];
};

Vertex cubeVertices[] = {
    // Position             // Color (RGB)
    {{-0.5f, -0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}}, // 0
    {{ 0.5f, -0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}}, // 1
    {{ 0.5f,  0.5f, -0.5f}, {0.0f, 0.0f, 1.0f}}, // 2
    {{-0.5f,  0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}}, // 3
    {{-0.5f, -0.5f,  0.5f}, {0.0f, 1.0f, 0.0f}}, // 4
    {{ 0.5f, -0.5f,  0.5f}, {0.0f, 0.0f, 1.0f}}, // 5
    {{ 0.5f,  0.5f,  0.5f}, {1.0f, 0.0f, 0.0f}}, // 6
    {{-0.5f,  0.5f,  0.5f}, {0.0f, 1.0f, 0.0f}}  // 7
};

std::uint32_t cubeIndices[] = {
    // Back (-Z)
    0, 2, 1,
    0, 3, 2,

    // Front (+Z)
    4, 5, 6,
    4, 6, 7,

    // Left (-X)
    0, 4, 7,
    0, 7, 3,

    // Right (+X)
    1, 2, 6,
    1, 6, 5,

    // Bottom (-Y)
    0, 1, 5,
    0, 5, 4,

    // Top (+Y)
    3, 7, 6,
    3, 6, 2
};
