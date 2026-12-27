#pragma once

#include <cstddef>
#include <funi/core/Logger.hpp>
#include <glad/gl.h>

class Image {
public:
  // Lifetime ----------------
  Image(GLenum target) : m_target(target) {
    glGenTextures(1, &m_handle);
  }

  ~Image() { destroy(); }

  Image(const Image &) = delete;
  Image &operator=(const Image &) = delete;

  Image(Image &&other) noexcept { moveFrom(std::move(other)); }

  Image &operator=(Image &&other) noexcept {
    if (this != &other) {
      destroy();
      moveFrom(std::move(other));
    }

    return *this;
  }

  void destroy() {
    if (!m_handle)
      return;

    glDeleteTextures(1, &m_handle);
    m_handle = 0;
  }

  // Binding ----------------
  void bind() const { glBindTexture(m_target, m_handle); }
  static void unbind(GLenum target) { glBindTexture(target, 0); }

  // Getters ----------------
  GLuint getNativeHandle() const { return m_handle; }
  GLenum getTarget() const { return m_target; }

  // Storage ----------------
  bool allocate(GLint levels, GLenum internalFormat,
                GLsizei width, GLsizei height = 1,
                GLsizei depth = 1) {
    if (!m_handle || m_allocated || levels <= 0 ||
        width <= 0 || height <= 0 || depth <= 0) {
      LOGE("Invalid image allocation");
      return false;
    }

    bind();

    switch (m_target) {
    case GL_TEXTURE_1D:
      glTexStorage1D(m_target, levels, internalFormat, width);
      break;

    case GL_TEXTURE_2D:
    case GL_TEXTURE_1D_ARRAY:
    case GL_TEXTURE_RECTANGLE:
    case GL_TEXTURE_CUBE_MAP:
      glTexStorage2D(m_target, levels, internalFormat, width, height);
      break;

    case GL_TEXTURE_3D:
    case GL_TEXTURE_2D_ARRAY:
    case GL_TEXTURE_CUBE_MAP_ARRAY:
      glTexStorage3D(m_target, levels, internalFormat, width, height, depth);
      break;

    default:
      LOGE("Unsupported image target");
      return false;
    }

    m_levels = levels;
    m_internalFormat = internalFormat;
    m_width = width;
    m_height = height;
    m_depth = depth;
    m_allocated = true;

    return true;
  }

  // Parameters ----------------
  void setFilter(GLenum minFilter, GLenum magFilter) {
    bind();
    glTexParameteri(m_target, GL_TEXTURE_MIN_FILTER, minFilter);
    glTexParameteri(m_target, GL_TEXTURE_MAG_FILTER, magFilter);
  }

  void setWrap(GLenum s, GLenum t = GL_REPEAT, GLenum r = GL_REPEAT) {
    bind();
    glTexParameteri(m_target, GL_TEXTURE_WRAP_S, s);

    if (m_target != GL_TEXTURE_1D)
      glTexParameteri(m_target, GL_TEXTURE_WRAP_T, t);

    if (m_target == GL_TEXTURE_3D ||
        m_target == GL_TEXTURE_2D_ARRAY ||
        m_target == GL_TEXTURE_CUBE_MAP ||
        m_target == GL_TEXTURE_CUBE_MAP_ARRAY)
      glTexParameteri(m_target, GL_TEXTURE_WRAP_R, r);
  }

  // Getters ----------------
  bool isAllocated() const { return m_allocated; }
  GLint getLevels() const { return m_levels; }
  GLenum getInternalFormat() const { return m_internalFormat; }
  GLsizei getWidth() const { return m_width; }
  GLsizei getHeight() const { return m_height; }
  GLsizei getDepth() const { return m_depth; }

private:
  // Internal Lifetime ----------------
  void moveFrom(Image &&other) {
    m_handle = std::exchange(other.m_handle, 0);
    m_target = other.m_target;

    m_levels = std::exchange(other.m_levels, 0);
    m_internalFormat = std::exchange(other.m_internalFormat, 0);
    m_width = std::exchange(other.m_width, 0);
    m_height = std::exchange(other.m_height, 0);
    m_depth = std::exchange(other.m_depth, 0);
    m_allocated = std::exchange(other.m_allocated, false);
  }

private:
  GLuint m_handle = 0;
  GLenum m_target;

  GLint m_levels = 0;
  GLenum m_internalFormat = 0;

  GLsizei m_width = 0;
  GLsizei m_height = 0;
  GLsizei m_depth = 0;

  bool m_allocated = false;
};
