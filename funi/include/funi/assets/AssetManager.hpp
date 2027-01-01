#pragma once

#include <funi/core/AABB.hpp>
#include <funi/core/Handle.hpp>
#include <funi/core/RangeAllocator.hpp>
#include <funi/core/SlotMap.hpp>
#include <funi/core/UUID.hpp>
#include <funi/opengl/Buffer.hpp>
#include <funi/opengl/Cubemap.hpp>
#include <funi/opengl/Texture.hpp>
#include <funi/renderer/ResourceManager.hpp>
#include <funi/renderer/shaderio.hpp>

#include <cstdint>
#include <set>
#include <stb_image.h>
#include <vector>

enum BRDF_TYPE : uint8_t {
  BRDF_NONE = 0,
  BRDF_PHONG,
  BRDF_PBR,
};

struct Mesh {
  UUID id;
  std::string name;
  std::string path;

  uint numVertex = 0;
  uint numIndices = 0;
  uint vertexOffset = 0;
  uint indicesOffset = 0;

  AABB aabb;
};

enum ImageType : uint8_t {
  IMAGE_ALBEDO = 0,
  IMAGE_NORMAL,
  IMAGE_ROUGHNESS,
  IMAGE_METALNESS,
  IMAGE_AO,
  IMAGE_EMISSION,
  IMAGE_ARM,
  IMAGE_GENERIC_RGBA8,
};

struct Image {
  UUID id;
  std::string name;
  std::string path;
  ImageType type;
  Handle<Texture> texture;
};

struct EnvMap {
  UUID id;
  std::string name;
  std::string path;
  Handle<Cubemap> cubemap;
};

struct Material {
  UUID id;
  std::string name;
  BRDF_TYPE shading = BRDF_TYPE::BRDF_NONE;
  glm::vec3 albedo = {1, 1, 1};
  glm::vec3 emission = {0, 0, 0};
  float roughness = 1.0f;
  float metalness = 0.0f;
  float emissionIntensity = 0.0f;
  Handle<Image> albedoTx;
  Handle<Image> normalTx;
  Handle<Image> aoTx;
  Handle<Image> roughnessTx;
  Handle<Image> metalnessTx;
  Handle<Image> emissionTx;
};

class AssetManager {
public:
  AssetManager(ResourceManager *resourceManager);
  ~AssetManager() { destroy(); }

  void destroy();

  template <typename T> T &get(Handle<T> ref) {
    if constexpr (std::is_same_v<T, Mesh>)
      return m_meshes.get(ref);
    else if constexpr (std::is_same_v<T, Image>)
      return m_images.get(ref);
    else if constexpr (std::is_same_v<T, EnvMap>)
      return m_envmaps.get(ref);
    else if constexpr (std::is_same_v<T, Material>)
      return m_materials.get(ref);
    else {
      LOGE("Asset type unrecognized")
      return nullptr;
    }
  }

  template <typename T> const T &get(Handle<T> ref) const { return get(ref); }

  bool loadMesh(std::string path, std::vector<Handle<Mesh>> &meshes,
                std::vector<Handle<Material>> &materials);

  Handle<Image> loadImage(std::string path, ImageType type);

  Handle<EnvMap> loadEnvMap(std::string path);

  Handle<Material> createMaterial();

  template <typename T> void destroy(Handle<T> ref) {
    if constexpr (std::is_same_v<T, Mesh>) {
      Mesh &mesh = get(ref);

      m_vertexAllocator.release(mesh.vertexOffset, mesh.numVertex);
      m_indexAllocator.release(mesh.indicesOffset, mesh.numIndices);
      m_meshes.destroy(ref);

      m_dirtyMeshInfo.insert(ref.index);
    } else if constexpr (std::is_same_v<T, Image>) {
      m_resources->destroy(get(ref).texture);
      m_images.destroy(ref);
    } else if constexpr (std::is_same_v<T, EnvMap>) {
      m_resources->destroy(get(ref).texture);
      m_envmaps.destroy(ref);
    } else if constexpr (std::is_same_v<T, Material>) {
      m_materials.destroy(ref);
      m_dirtyMaterials.insert(ref.index);
    } else {
      LOGE("Asset type unrecognized")
    }
  }

  void markDirty(Handle<Material> ref) { m_dirtyMaterials.insert(ref.index); }

  bool updateBuffers();

  Handle<Mesh> getDefaultMesh();
  Handle<Material> getDefaultMaterial();

private:
  inline uint64_t ImageHandleToPointer(Handle<Image>) const;
  GPU_MeshInfo MeshIdxToGPU(uint32_t idx) const;
  GPU_Material MaterialIdxToGPU(uint32_t idx) const;

private:
  SlotMap<Mesh> m_meshes;
  SlotMap<Image> m_images;
  SlotMap<EnvMap> m_envmaps;
  SlotMap<Material> m_materials;

  Handle<VAO> m_vao;
  RangeAllocator m_vertexAllocator;
  RangeAllocator m_indexAllocator;

  Handle<Buffer> m_meshInfoB;
  Handle<Buffer> m_materialB;

  std::set<uint32_t> m_dirtyMeshInfo;
  std::set<uint32_t> m_dirtyMaterials;

  ResourceManager *m_resources;
};
