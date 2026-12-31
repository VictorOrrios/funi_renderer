#include "funi/renderer/shaderio.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include <cstdint>
#include <funi/scene/SceneGraph.hpp>

bool SceneGraph::updateBuffers() {
  if (!m_dirty)
    return true;
  if (m_dirtyNodes.size() == 0) {
    LOGW("SceneGraph dirty but nothing to update")
    return false;
  }

  glm::mat4 *modelMap = static_cast<glm::mat4 *>(m_modelMat.map());
  GPU_Object *objectMap = static_cast<GPU_Object *>(m_objectInfo.map());
  GPU_AABB *aabbMap = static_cast<GPU_AABB *>(m_aabbs.map());
  GPU_Light *lightMap = static_cast<GPU_Light *>(m_lightInfo.map());

  for (auto &idx : m_dirtyNodes) {
    const auto &slot = m_scene.getSlot(idx);
    if (slot.occupied) {
      const auto &n = *slot.object;
      modelMap[idx] = n.transform.modelWorld;
    }
  }

  m_dirty = false;
  m_dirtyNodes.clear();
  return true;
}
