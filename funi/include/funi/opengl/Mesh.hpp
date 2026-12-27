#pragma once

#include "funi/opengl/Buffer.hpp"
#include <cstddef>
#include <cstring>
#include <funi/core/Logger.hpp>
#include <glad/gl.h>
#include <vector>

class MeshObject {
public:
  // Lifetime ----------------
  MeshObject() { glGenVertexArrays(1, &m_vao); }
  ~MeshObject() { destroy(); }

  MeshObject(const MeshObject &) = delete;
  MeshObject &operator=(const MeshObject &) = delete;
  MeshObject(MeshObject &&other) noexcept { moveFrom(std::move(other)); }
  MeshObject &operator=(MeshObject &&other) noexcept {
    if (this != &other) {
      destroy();
      moveFrom(std::move(other));
    }

    return *this;
  }

  void destroy() {
    for (auto &vb : m_vertexBuffers)
      vb.destroy();
    m_ebo.destroy();
    glDeleteVertexArrays(1, &m_vao);
    m_numElements = 0;
    m_numVertexPerElement = 0;
    m_numVertex = 0;
  }

  // Binding ----------------
  void bind() const { glBindVertexArray(m_vao); }
  static void unbind(GLenum target) { glBindVertexArray(0); }

  enum class AttributeType {
      FLOAT,
      INTEGER,
      DOUBLE
  };

  void setVertexAttribute(
      GLuint index,
      GLint size,
      GLenum dataType,
      AttributeType attributeType,
      GLsizei stride,
      size_t offset
  ) {
      switch (attributeType) {
          case AttributeType::FLOAT:
              glVertexAttribPointer(
                  index, size, dataType, GL_FALSE,
                  stride, (void*)offset
              );
              break;

          case AttributeType::INTEGER:
              glVertexAttribIPointer(
                  index, size, dataType,
                  stride, (void*)offset
              );
              break;

          case AttributeType::DOUBLE:
              glVertexAttribLPointer(
                  index, size, dataType,
                  stride, (void*)offset
              );
              break;
      }

      glEnableVertexAttribArray(index);
  }

private:
  // Internal Lifetime ----------------
  void moveFrom(MeshObject &&other) {}

private:
  GLuint m_vao;
  std::vector<Buffer> m_vertexBuffers;
  Buffer m_ebo =
      Buffer(GL_ELEMENT_ARRAY_BUFFER, GL_STATIC_DRAW, GL_MAP_WRITE_BIT);

  uint m_numElements = 0;
  uint m_numVertexPerElement = 0;
  uint m_numVertex = 0;
};
