#pragma once

#include "render/MeshData.h"

namespace Render::Primitives {

MeshData Cube(float halfSize = 0.5f);

// Flat XZ plane centered at origin, at y = 0.
MeshData Plane(float halfSize = 1.0f);

} // namespace Render::Primitives
