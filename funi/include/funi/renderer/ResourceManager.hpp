#pragma once

#include <funi/core/Handle.hpp>
#include <funi/core/SlotMap.hpp>

#include <funi/opengl/Buffer.hpp>
#include <funi/opengl/ComputePipeline.hpp>
#include <funi/opengl/Cubemap.hpp>
#include <funi/opengl/RasterPipeline.hpp>
#include <funi/opengl/Texture.hpp>
#include <funi/opengl/VAO.hpp>

class ResourceManager {
public:
  ResourceManager() {}
  ~ResourceManager() { destroy(); }

  void destroy();

  template <typename T> T &get(Handle<T> ref) {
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
  template <typename T> const T &get(Handle<T> ref) const { get(ref); }

  Handle<Buffer> createBuffer(GLenum target, GLenum usage = GL_DYNAMIC_DRAW,
                              GLbitfield storageFlags = 0);
  Handle<Cubemap> createCubemap(const CubemapDesc &desc);
  Handle<Texture> createTexture(const TextureDesc &desc);
  Handle<VAO> createVAO();
  Handle<ComputePipeline> createComputePipeline(const char *shaderName);
  Handle<RasterPipeline>
  createRasterPipeline(const char *vname, const char *fname,
                       const std::vector<VertexAttribute> &vertexLayout);

  template <typename T> void destroy(Handle<T> ref) {
    if constexpr (std::is_same_v<T, Buffer>)
      return m_buffers.destroy(ref);
    else if constexpr (std::is_same_v<T, Cubemap>)
      return m_cubemaps.destroy(ref);
    else if constexpr (std::is_same_v<T, Texture>)
      return m_textures.destroy(ref);
    else if constexpr (std::is_same_v<T, VAO>)
      return m_VAOs.destroy(ref);
    else if constexpr (std::is_same_v<T, ComputePipeline>)
      return m_computes.destroy(ref);
    else if constexpr (std::is_same_v<T, RasterPipeline>)
      return m_rasters.destroy(ref);
    else {
      LOGE("Resource type unrecognized")
    }
  }

private:
  SlotMap<Buffer> m_buffers;
  SlotMap<Cubemap> m_cubemaps;
  SlotMap<Texture> m_textures;
  SlotMap<VAO> m_VAOs;
  SlotMap<ComputePipeline> m_computes;
  SlotMap<RasterPipeline> m_rasters;
};
