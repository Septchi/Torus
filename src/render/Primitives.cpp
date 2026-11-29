#include "render/Primitives.h"

namespace Render::Primitives {

MeshData Cube(float s) {
    MeshData d;
    d.vertices = {
        // front (+Z)
        {{-s, -s, s}, {1.0f, 0.0f, 0.0f}},
        {{s, -s, s}, {0.0f, 1.0f, 0.0f}},
        {{s, s, s}, {0.0f, 0.0f, 1.0f}},
        {{-s, s, s}, {1.0f, 1.0f, 0.0f}},
        // back (-Z)
        {{-s, -s, -s}, {1.0f, 0.5f, 0.0f}},
        {{s, -s, -s}, {0.5f, 1.0f, 0.0f}},
        {{s, s, -s}, {0.0f, 0.5f, 1.0f}},
        {{-s, s, -s}, {1.0f, 0.0f, 1.0f}},
    };
    d.indices = {
        0, 1, 2, 2, 3, 0, // front
        4, 5, 6, 6, 7, 4, // back
        0, 1, 5, 5, 4, 0, // bottom
        2, 3, 7, 7, 6, 2, // top
        1, 2, 6, 6, 5, 1, // right
        0, 3, 7, 7, 4, 0, // left
    };
    return d;
}

MeshData Plane(float s) {
    MeshData d;
    d.vertices = {
        {{-s, 0.0f, -s}, {0.30f, 0.30f, 0.35f}},
        {{s, 0.0f, -s}, {0.30f, 0.30f, 0.35f}},
        {{s, 0.0f, s}, {0.30f, 0.30f, 0.35f}},
        {{-s, 0.0f, s}, {0.30f, 0.30f, 0.35f}},
    };
    d.indices = {0, 1, 2, 2, 3, 0};
    return d;
}

} // namespace Render::Primitives
