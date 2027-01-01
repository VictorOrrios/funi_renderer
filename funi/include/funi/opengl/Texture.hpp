#pragma once

#include <cstdint>
#include <utility>

#include <funi/core/Logger.hpp>
#include <funi/opengl/FormatLUT.hpp>
#include <glad/gl.h>

struct TextureDesc {
  GLenum target = GL_TEXTURE_2D;
  GLenum format = GL_RGBA8;

  uint32_t width = 0;
  uint32_t height = 0;
  uint32_t layers = 1;
};

class Texture {
public:
  // Lifetime ----------------
  Texture(const TextureDesc &desc) : m_desc(desc) {
    switch (desc.target) {
    case GL_TEXTURE_2D:
    case GL_TEXTURE_2D_ARRAY:
      glGenTextures(1, &m_handle);
      break;
    default:
      LOGE("Unsupported texture target");
      break;
    }
  }

  ~Texture() { destroy(); }

  Texture(const Texture &) = delete;
  Texture &operator=(const Texture &) = delete;

  Texture(Texture &&other) noexcept { moveFrom(std::move(other)); }

  Texture &operator=(Texture &&other) noexcept {
    if (this != &other) {
      destroy();
      moveFrom(std::move(other));
    }
    return *this;
  }

  void destroy() {
    if (m_handle) {
      glDeleteTextures(1, &m_handle);
      m_handle = 0;
    }

    m_allocated = false;
  }

  // Operations ----------------
  bool allocate();
  bool upload(const void *data, GLenum type);
  bool generateMipMaps();
  bool resize(uint32_t width, uint32_t height);

  // Binding ----------------
  void bind(uint32_t unit) const {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(m_desc.target, m_handle);
  }

  // Getters ----------------
  const TextureDesc &getDesc() const { return m_desc; }
  GLuint getNativeHandle() const { return m_handle; }
  GLuint64 getPointer() const { return m_gpuPtr; }
  bool isAllocated() const { return m_allocated; }

private:
  // Internal Lifetime ----------------
  void moveFrom(Texture &&other) noexcept {
    m_handle = std::exchange(other.m_handle, 0);
    m_gpuPtr = std::exchange(other.m_gpuPtr, 0);
    m_desc = other.m_desc;
    m_allocated = std::exchange(other.m_allocated, false);
  }

private:
  GLuint m_handle = 0;
  GLuint64 m_gpuPtr = 0;
  TextureDesc m_desc{};
  bool m_allocated = false;
};
