#include "scene/Scene.h"

void Scene::Update(float dt) {
    for (auto &o : m_objects) {
        o.rotationAngle += o.rotationSpeed * dt;
    }
}
