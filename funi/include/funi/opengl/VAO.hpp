#pragma once

#include <cstddef>
#include <utility>
#include <vector>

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
                           size_t offset = 0, bool normalized = false);

  // Element buffer ----------------
  void loadElementBuffer(size_t dataSize, const void *data);

  // Getters ----------------
  GLuint getNativeHandle() const { return m_vao; }
  bool hasElementBuffer() const { return m_hasEBO; }

private:
  // Internal lifetime ----------------
  void moveFrom(VAO &&other) noexcept {
    m_vao = std::exchange(other.m_vao, 0);

    m_vertexBuffers = std::move(other.m_vertexBuffers);
    m_ebo = std::move(other.m_ebo);

    m_hasEBO = std::exchange(other.m_hasEBO, false);
  }

private:
  GLuint m_vao = 0;

  std::vector<Buffer> m_vertexBuffers;

  Buffer m_ebo =
      Buffer(GL_ELEMENT_ARRAY_BUFFER, GL_STATIC_DRAW, GL_MAP_WRITE_BIT);

  bool m_hasEBO = false;
};
