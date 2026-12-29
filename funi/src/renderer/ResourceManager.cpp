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

Handle<Buffer> ResourceManager::createBuffer(GLenum target, GLenum usage,
                                             GLbitfield storageFlags) {
  return m_buffers.emplace(target, usage, storageFlags);
}

Handle<Cubemap> ResourceManager::createCubemap(const CubemapDesc &desc) {
  return m_cubemaps.emplace(desc);
}

Handle<Texture> ResourceManager::createTexture(const TextureDesc &desc) {
  return m_textures.emplace(desc);
}

Handle<VAO> ResourceManager::createVAO() { return m_VAOs.emplace(); }

Handle<ComputePipeline>
ResourceManager::createComputePipeline(const char *shaderName) {
  return m_computes.emplace(shaderName);
}

Handle<RasterPipeline> ResourceManager::createRasterPipeline(
    const char *vname, const char *fname,
    const std::vector<VertexAttribute> &vertexLayout) {
  return m_rasters.emplace(vname, fname, vertexLayout);
}
