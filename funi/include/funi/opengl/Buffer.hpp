#pragma once

#include <cstddef>
#include <cstring>
#include <funi/core/Logger.hpp>
#include <glad/gl.h>

class Buffer {
public:
  // Lifetime ----------------
  Buffer(GLenum target, GLenum usage = GL_DYNAMIC_DRAW,
         GLbitfield storageFlags = 0)
      : m_target(target), m_usage(usage), m_storageFlags(storageFlags),
        m_immutable(storageFlags != 0),
        m_mapFlags(storageFlags != 0
                       ? storageFlags & (GL_MAP_READ_BIT | GL_MAP_WRITE_BIT)
                       : GL_MAP_WRITE_BIT) {

    if (storageFlags & (GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT)) {
      LOGW("Persistent mapping is not supported");
    }

    glGenBuffers(1, &m_handle);
  }

  ~Buffer() { destroy(); }

  Buffer(const Buffer &) = delete;
  Buffer &operator=(const Buffer &) = delete;

  Buffer(Buffer &&other) noexcept { moveFrom(std::move(other)); }

  Buffer &operator=(Buffer &&other) noexcept {
    if (this != &other) {
      destroy();
      moveFrom(std::move(other));
    }

    return *this;
  }

  void destroy();

  // Binding ----------------
  void bind() const { glBindBuffer(m_target, m_handle); }
  void unbind() const { glBindBuffer(m_target, 0); }

  // Getters ----------------
  GLuint getNativeHandle() const { return m_handle; }
  GLenum getTarget() const { return m_target; }
  size_t getSize() const { return m_size; }
  bool isImmutable() const { return m_immutable; }
  bool isAllocated() const { return m_allocated; }
  bool isMapped() const { return m_mapped; }

  // Allocation ----------------
  bool allocate(size_t size, const void *data = nullptr);
  bool resize(size_t newSize);

  // Upload ----------------
  bool upload(size_t size, const void *data, size_t offset = 0);

  // Mapping ----------------
  void *map() { return map(0, m_size); }
  void *map(size_t offset, size_t size) {
    return mapRange(offset, size, m_mapFlags);
  }
  void unmap();

private:
  // Internal Mapping ----------------
  void *mapRange(size_t offset, size_t size, GLbitfield flags);

  // Internal Lifetime ----------------
  void moveFrom(Buffer &&other) {
    m_handle = std::exchange(other.m_handle, 0);
    m_target = other.m_target;
    m_usage = other.m_usage;
    m_storageFlags = other.m_storageFlags;
    m_immutable = other.m_immutable;
    m_mapFlags = other.m_mapFlags;

    m_size = std::exchange(other.m_size, 0);
    m_allocated = std::exchange(other.m_allocated, false);
    m_mapped = std::exchange(other.m_mapped, false);
  }

private:
  GLuint m_handle = 0;

  GLenum m_target;
  GLenum m_usage;
  GLbitfield m_storageFlags;
  GLbitfield m_mapFlags;

  size_t m_size = 0;

  bool m_immutable = false;
  bool m_allocated = false;
  bool m_mapped = false;
};
