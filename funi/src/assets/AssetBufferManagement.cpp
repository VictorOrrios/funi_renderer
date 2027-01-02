#include "funi/renderer/shaderio.hpp"
#include <funi/assets/AssetManager.hpp>

inline uint64_t AssetManager::ImageHandleToPointer(Handle<Image> handle) const {
  if (m_images.valid(handle)) {
    return m_resources->get(m_images.get(handle).texture).getPointer();
  } else {
    return 0;
  }
}

GPU_MeshInfo AssetManager::MeshIdxToGPU(uint32_t idx) const {
  auto &mSlot = m_meshes.getSlot(idx);
  if (!mSlot.occupied)
    return {}; // Invalid
  else {
    auto &mesh = *mSlot.object;
    return {
        .minAABB = glm::vec4(mesh.aabb.min, 0),
        .maxAABB = glm::vec4(mesh.aabb.max, 0),
        .numVertex = mesh.numVertex,
        .numIndices = mesh.numIndices,
        .vertexOffset = mesh.vertexOffset,
        .indicesOffset = mesh.indicesOffset,
        .generation = mSlot.generation,
    };
  }
}

GPU_Material AssetManager::MaterialIdxToGPU(uint32_t idx) const {
  auto &mSlot = m_materials.getSlot(idx);
  if (!mSlot.occupied)
    return {}; // Invalid
  else {
    auto &material = *mSlot.object;
    return {
        .albedo = glm::vec4(material.albedo, 0),
        .emission = glm::vec4(material.emission, material.emissionIntensity),
        .albedoTx = ImageHandleToPointer(material.albedoTx),
        .normalTx = ImageHandleToPointer(material.normalTx),
        .aoTx = ImageHandleToPointer(material.aoTx),
        .roughnessTx = ImageHandleToPointer(material.roughnessTx),
        .metalnessTx = ImageHandleToPointer(material.metalnessTx),
        .emissionTx = ImageHandleToPointer(material.emissionTx),
        .roughness = material.roughness,
        .metalness = material.metalness,
        .shading = (uint)material.shading,
        .generation = mSlot.generation,
    };
  }
}

bool AssetManager::updateBuffers() {

  if (m_dirtyMeshInfo.size() > 0) {
    auto &meshInfoB = m_resources->get(m_meshInfoB);

    if (m_dirtyMeshInfo.size() == 1) {
      uint32_t idx = *m_dirtyMeshInfo.begin();
      GPU_MeshInfo *infoMap = static_cast<GPU_MeshInfo *>(
          meshInfoB.map(idx * sizeof(GPU_MeshInfo), sizeof(GPU_MeshInfo)));
      infoMap[0] = MeshIdxToGPU(idx);
    } else {
      GPU_MeshInfo *infoMap = static_cast<GPU_MeshInfo *>(meshInfoB.map());
      for (auto &idx : m_dirtyMeshInfo)
        infoMap[idx] = MeshIdxToGPU(idx);
    }
  }

  if (m_dirtyMaterials.size() > 0) {
    auto &materialB = m_resources->get(m_materialB);

    if (m_dirtyMaterials.size() == 1) {
      uint32_t idx = *m_dirtyMaterials.begin();
      GPU_Material *infoMap = static_cast<GPU_Material *>(
          materialB.map(idx * sizeof(GPU_Material), sizeof(GPU_Material)));
      infoMap[0] = MaterialIdxToGPU(idx);
    } else {
      GPU_Material *infoMap = static_cast<GPU_Material *>(materialB.map());
      for (auto &idx : m_dirtyMaterials)
        infoMap[idx] = MaterialIdxToGPU(idx);
    }
  }

  m_dirtyMeshInfo.clear();
  m_dirtyMaterials.clear();

  return true;
}
