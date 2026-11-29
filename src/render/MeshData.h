#pragma once

#include "render/Vertex.h"
#include <vector>

namespace Render {

struct MeshData {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
};

} // namespace Render
