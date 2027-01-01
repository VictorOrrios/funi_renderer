#pragma once

#include <glm/glm.hpp>
struct AABB {
  glm::vec3 min;
  glm::vec3 max;

  void applyTransform(const glm::mat4 &mat) {
    glm::vec3 newMin(FLT_MAX);
    glm::vec3 newMax(-FLT_MAX);

    for (int i = 0; i < 8; ++i) {
      glm::vec3 corner((i & 1) ? max.x : min.x, (i & 2) ? max.y : min.y,
                       (i & 4) ? max.z : min.z);

      glm::vec4 transformed = mat * glm::vec4(corner, 1.0f);

      glm::vec3 p = glm::vec3(transformed) / transformed.w;

      newMin = glm::min(newMin, p);
      newMax = glm::max(newMax, p);
    }

    min = newMin;
    max = newMax;
  }
};
