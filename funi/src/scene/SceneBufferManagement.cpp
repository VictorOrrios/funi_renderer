#include <funi/renderer/shaderio.hpp>
#include <funi/scene/SceneGraph.hpp>

#include <cstdint>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/fwd.hpp>

GPU_Instance SceneGraph::MeshComponentIdxToGPU(uint32_t idx) const {
  auto &mcSlot = m_meshComponent.getSlot(idx);
  if (!mcSlot.occupied)
    return {.active = 0};

  auto &mc = *mcSlot.object;
  auto &node = m_scene.get(mc.owner);

  if (!node.enabled)
    return {.active = 0};
  else
    return {.modelWorld = node.transform.modelWorld,
            .minAABB = glm::vec4(mc.aabb.min, 0),
            .maxAABB = glm::vec4(mc.aabb.max, 0),
            .meshID = mc.mesh.index,
            .meshGen = mc.mesh.generation,
            .materialID = mc.material.index,
            .materialGen = mc.material.generation,
            .active = 1};
}

GPU_Light SceneGraph::LightComponentIdxToGPU(uint32_t idx) const {
  auto &lcSlot = m_lightComponent.getSlot(idx);
  if (!lcSlot.occupied)
    return {.active = 0};

  auto &lc = *lcSlot.object;
  auto &node = m_scene.get(lc.owner);

  if (!node.enabled)
    return {.active = 0};
  else {
    glm::vec3 pos;
    glm::quat rot;
    float scale;
    extractTRS(node.transform.modelWorld, pos, rot, scale);
    glm::vec3 direction = glm::normalize(rot * glm::vec3(0.0f, -1.0f, 0.0f));

    return {.position = glm::vec4(pos, 0),
            .direction = glm::vec4(direction, 0),
            .color = glm::vec4(lc.color, lc.instensity),
            .active = 1,
            .type = (uint)lc.type,
            .range = lc.range,
            .attenuation = lc.attenuation};
  }
}

bool SceneGraph::updateBuffers() {

  if (m_dirtyMeshComp.size() > 0) {
    auto &instances = m_resourceManager->get(m_instances);

    if (m_dirtyMeshComp.size() == 1) {
      uint32_t idx = *m_dirtyMeshComp.begin();
      GPU_Instance *instanceMap = static_cast<GPU_Instance *>(
          instances.map(idx * sizeof(GPU_Instance), sizeof(GPU_Instance)));
      instanceMap[0] = MeshComponentIdxToGPU(idx);
    } else {
      GPU_Instance *instanceMap = static_cast<GPU_Instance *>(instances.map());
      for (auto &idx : m_dirtyMeshComp)
        instanceMap[idx] = MeshComponentIdxToGPU(idx);
    }
  }

  if (m_dirtyLightComp.size() > 0) {
    auto &lights = m_resourceManager->get(m_lights);

    if (m_dirtyLightComp.size() == 1) {
      uint32_t idx = *m_dirtyLightComp.begin();
      GPU_Light *lightMap = static_cast<GPU_Light *>(
          lights.map(idx * sizeof(GPU_Light), sizeof(GPU_Light)));
      lightMap[0] = LightComponentIdxToGPU(idx);
    } else {
      GPU_Light *lightMap = static_cast<GPU_Light *>(lights.map());
      for (auto &idx : m_dirtyMeshComp)
        lightMap[idx] = LightComponentIdxToGPU(idx);
    }
  }

  m_dirtyMeshComp.clear();
  m_dirtyLightComp.clear();
  return true;
}
