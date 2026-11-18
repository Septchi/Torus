#pragma once

#include <glm/ext/matrix_clip_space.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

using Vec2 = glm::vec2;
using Vec3 = glm::vec3;
using Vec4 = glm::vec4;
using Mat4 = glm::mat4;
using Quat = glm::quat;

inline Mat4 Perspective(float fovYRadians, float aspect, float nearZ,
                        float farZ) {
    return glm::perspective(fovYRadians, aspect, nearZ, farZ);
}
