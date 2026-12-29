#include "funi/opengl/Buffer.hpp"
#include "funi/opengl/ComputePipeline.hpp"
#include "funi/opengl/RasterPipeline.hpp"
#include "funi/opengl/Texture.hpp"
#include <funi/core/Logger.hpp>
#include <funi/renderer/ResourceManager.hpp>

void ResourceManager::destroy() {
  m_computes.clear();
  m_rasters.clear();
  m_buffers.clear();
  m_cubemaps.clear();
  m_textures.clear();
  m_VAOs.clear();
}

template <typename T> T &ResourceManager::get(Handle<T> ref) {
  if constexpr (std::is_same_v<T, Buffer>)
    return m_buffers.get(ref);
  else if constexpr (std::is_same_v<T, Cubemap>)
    return m_cubemaps.get(ref);
  else if constexpr (std::is_same_v<T, Texture>)
    return m_textures.get(ref);
  else if constexpr (std::is_same_v<T, VAO>)
    return m_VAOs.get(ref);
  else if constexpr (std::is_same_v<T, ComputePipeline>)
    return m_computes.get(ref);
  else if constexpr (std::is_same_v<T, RasterPipeline>)
    return m_rasters.get(ref);
  else {
    LOGE("Resource type unrecognized")
    return nullptr;
  }
}

Handle<Buffer> ResourceManager::createBuffer(GLenum target, GLenum usage,
                                          GLbitfield storageFlags) {
  auto ref = m_buffers.emplace();
  m_buffers.get(ref) = Buffer(target, usage, storageFlags);
  return ref;
}

Handle<Cubemap> ResourceManager::createCubemap(const CubemapDesc &desc) {
  auto ref = m_cubemaps.emplace();
  m_cubemaps.get(ref) = Cubemap(desc);
  return ref;
}

Handle<Texture> ResourceManager::createTexture(const TextureDesc &desc) {
  auto ref = m_textures.emplace();
  m_textures.get(ref) = Texture(desc);
  return ref;
}

Handle<VAO> ResourceManager::createVAO() { return m_VAOs.emplace(); }
Handle<ComputePipeline>
ResourceManager::createComputePipeline(const char *shaderName) {
  auto ref = m_computes.emplace();
  m_computes.get(ref) = ComputePipeline(shaderName);
  return ref;
}

Handle<RasterPipeline> ResourceManager::createRasterPipeline(
    const char *vname, const char *fname,
    const std::vector<VertexAttribute> &vertexLayout) {
  auto ref = m_rasters.emplace();
  m_rasters.get(ref) = RasterPipeline(vname, fname, vertexLayout);
  return ref;
}
