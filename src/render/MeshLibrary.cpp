#include "render/MeshLibrary.h"

namespace Render {

Mesh *MeshLibrary::Load(const std::string &name, const MeshData &data) {
    auto mesh = std::make_unique<Mesh>(data);
    Mesh *raw = mesh.get();
    m_meshes[name] = std::move(mesh); // replaces if already present
    return raw;
}

Mesh *MeshLibrary::Get(const std::string &name) const {
    auto it = m_meshes.find(name);
    return it == m_meshes.end() ? nullptr : it->second.get();
}

} // namespace Render
