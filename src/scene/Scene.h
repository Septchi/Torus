#pragma once

#include "scene/RenderObject.h"
#include <vector>

class Scene {
  public:
    void Update(float dt);

    void Add(RenderObject obj) { m_objects.push_back(std::move(obj)); }

    const std::vector<RenderObject> &Objects() const { return m_objects; }
    std::vector<RenderObject> &Objects() { return m_objects; }

  private:
    std::vector<RenderObject> m_objects;
};
