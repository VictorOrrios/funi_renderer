#pragma once

#include <algorithm>
#include <cstdint>
#include <utility>

#include <funi/core/Logger.hpp>
#include <funi/opengl/FormatLUT.hpp>
#include <glad/gl.h>

enum class CubemapFace : uint8_t {
  PositiveX = 0,
  NegativeX,
  PositiveY,
  NegativeY,
  PositiveZ,
  NegativeZ
};

struct CubemapDesc {
  GLenum format = GL_RGBA16F;

  uint32_t width = 0;
  uint32_t mipLevels = 1;
};

class Cubemap {
public:
  // Lifetime ----------------
  Cubemap(const CubemapDesc &desc) : m_desc(desc) {
    glGenTextures(1, &m_handle);
  }

  ~Cubemap() { destroy(); }

  Cubemap(const Cubemap &) = delete;
  Cubemap &operator=(const Cubemap &) = delete;

  Cubemap(Cubemap &&other) noexcept { moveFrom(std::move(other)); }

  Cubemap &operator=(Cubemap &&other) noexcept {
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
  bool upload(CubemapFace face, const void *data, GLenum type,
              uint32_t level = 0);
  bool generateMipMaps();

  // Binding ----------------
  void bind(uint32_t unit) const {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_handle);
  }

  // Getters ----------------
  const CubemapDesc &getDesc() const { return m_desc; }
  GLuint getNativeHandle() const { return m_handle; }
  bool isAllocated() const { return m_allocated; }

private:
  // Internal Lifetime ----------------
  void moveFrom(Cubemap &&other) noexcept {
    m_handle = std::exchange(other.m_handle, 0);
    m_desc = other.m_desc;
    m_allocated = std::exchange(other.m_allocated, false);
  }

private:
  GLuint m_handle = 0;
  CubemapDesc m_desc{};
  bool m_allocated = false;
};
