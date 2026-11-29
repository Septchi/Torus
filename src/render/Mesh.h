#pragma once
#include "render/MeshData.h"
#include "render/Vertex.h"
#include <vector>

namespace Render {

class Mesh {
  public:
    Mesh(const std::vector<Vertex> &vertices,
         const std::vector<unsigned int> &indices);
    explicit Mesh(const MeshData &data);
    ~Mesh();

    Mesh(const Mesh &) = delete;
    Mesh &operator=(const Mesh &) = delete;

    void Draw() const;

  private:
    unsigned int m_vao = 0;
    unsigned int m_vbo = 0;
    unsigned int m_ebo = 0;
    unsigned int m_indexCount = 0;
};

} // namespace Render
