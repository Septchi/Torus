#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <string>

struct RenderObject {
    std::string meshKey; // lookup into MeshLibrary

    glm::vec3 position = {0.0f, 0.0f, 0.0f};
    glm::vec3 rotationAxis = {0.0f, 1.0f, 0.0f};
    float rotationSpeed = 0.0f; // radians per second
    float rotationAngle = 0.0f; // accumulated by Scene::Update
    glm::vec3 scale = {1.0f, 1.0f, 1.0f};

    glm::mat4 Model() const {
        glm::mat4 m = glm::translate(glm::mat4(1.0f), position);
        if (rotationAngle != 0.0f &&
            glm::dot(rotationAxis, rotationAxis) > 0.0f) {
            m = glm::rotate(m, rotationAngle, glm::normalize(rotationAxis));
        }
        m = glm::scale(m, scale);
        return m;
    }
};
