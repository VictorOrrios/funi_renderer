#pragma once

#include <algorithm>
#include <cstddef>
#include <limits>
#include <unordered_map>
#include <utility>

#include <funi/core/Logger.hpp>
#include <funi/opengl/Buffer.hpp>
#include <glad/gl.h>

class VAO {
public:
  enum class AttributeType { FLOAT, INTEGER, DOUBLE };

public:
  // Lifetime ----------------

  VAO() { glGenVertexArrays(1, &m_vao); }

  ~VAO() { destroy(); }

  VAO(const VAO &) = delete;
  VAO &operator=(const VAO &) = delete;

  VAO(VAO &&other) noexcept { moveFrom(std::move(other)); }

  VAO &operator=(VAO &&other) noexcept {
    if (this != &other) {
      destroy();
      moveFrom(std::move(other));
    }

    return *this;
  }

  void destroy();

  // Binding ----------------
  void bind() const { glBindVertexArray(m_vao); }
  static void unbind() { glBindVertexArray(0); }

  // Vertex attributes ----------------
  void loadVertexAttribute(GLuint index, GLint componentCount, size_t dataSize,
                           const void *data,
                           AttributeType attrType = AttributeType::FLOAT,
                           GLenum type = GL_FLOAT, GLsizei stride = 0,
                           size_t attributeOffset = 0, bool normalized = false,
                           size_t bufferOffset = 0);

  // Element buffer ----------------
  void loadElementBuffer(size_t dataSize, const void *data,
                         size_t bufferOffset = 0);

  // Getters ----------------
  GLuint getNativeHandle() const { return m_vao; }
  bool hasElementBuffer() const { return m_hasEBO; }

private:
  // Internal allocation ----------------
  bool ensureCapacity(Buffer &buffer, size_t requiredSize);

  // Internal lifetime ----------------
  void moveFrom(VAO &&other) noexcept {
    m_vao = std::exchange(other.m_vao, 0);

    m_vertexBuffers = std::move(other.m_vertexBuffers);
    m_ebo = std::move(other.m_ebo);

    m_hasEBO = std::exchange(other.m_hasEBO, false);
  }

private:
  GLuint m_vao = 0;

  std::unordered_map<GLuint, Buffer> m_vertexBuffers;
  Buffer m_ebo{GL_ELEMENT_ARRAY_BUFFER, GL_DYNAMIC_DRAW};

  bool m_hasEBO = false;
};
