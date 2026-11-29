#pragma once

#include "render/Mesh.h"
#include "render/MeshData.h"
#include <memory>
#include <string>
#include <unordered_map>

namespace Render {

class MeshLibrary {
  public:
    // Upload `data` under `name`. If `name` already exists, the old mesh
    // is destroyed and replaced. Returns a borrowed pointer (do not delete).
    Mesh *Load(const std::string &name, const MeshData &data);

    // Returns nullptr if the name is unknown.
    Mesh *Get(const std::string &name) const;

    bool Has(const std::string &name) const { return Get(name) != nullptr; }

  private:
    std::unordered_map<std::string, std::unique_ptr<Mesh>> m_meshes;
};

} // namespace Render
