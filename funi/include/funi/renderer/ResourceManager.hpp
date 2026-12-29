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
  ResourceManager();
  ~ResourceManager() { destroy(); }

  void destroy();

  template <typename T> T &get(Handle<T> ref);

  Handle<Buffer> createBuffer(GLenum target, GLenum usage = GL_DYNAMIC_DRAW,
                           GLbitfield storageFlags = 0);
  Handle<Cubemap> createCubemap(const CubemapDesc &desc);
  Handle<Texture> createTexture(const TextureDesc &desc);
  Handle<VAO> createVAO();
  Handle<ComputePipeline> createComputePipeline(const char *shaderName);
  Handle<RasterPipeline>
  createRasterPipeline(const char *vname, const char *fname,
                    const std::vector<VertexAttribute> &vertexLayout);

private:
  SlotMap<Buffer> m_buffers;
  SlotMap<Cubemap> m_cubemaps;
  SlotMap<Texture> m_textures;
  SlotMap<VAO> m_VAOs;
  SlotMap<ComputePipeline> m_computes;
  SlotMap<RasterPipeline> m_rasters;
};
