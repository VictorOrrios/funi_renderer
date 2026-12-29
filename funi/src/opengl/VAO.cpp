#include <funi/opengl/VAO.hpp>

void VAO::destroy() {
  for (auto &vb : m_vertexBuffers)
    vb.destroy();

  m_vertexBuffers.clear();

  m_ebo.destroy();

  if (m_vao) {
    glDeleteVertexArrays(1, &m_vao);
    m_vao = 0;
  }

  m_hasEBO = false;
}

void VAO::loadVertexAttribute(GLuint index, GLint componentCount,
                              size_t dataSize, const void *data,
                              AttributeType attrType, GLenum type,
                              GLsizei stride, size_t offset, bool normalized) {
  if (!m_vao || componentCount < 1 || componentCount > 4 || dataSize == 0 ||
      !data) {
    LOGE("Invalid vertex attribute. componentCount: {}, dataSize: {}",
         componentCount, dataSize);
    return;
  }

  bind();

  m_vertexBuffers.emplace_back(GL_ARRAY_BUFFER, GL_STATIC_DRAW,
                               GL_MAP_WRITE_BIT);

  Buffer &buffer = m_vertexBuffers.back();
  buffer.allocate(dataSize, const_cast<void *>(data));

  const void *ptr = reinterpret_cast<const void *>(offset);

  switch (attrType) {
  case AttributeType::FLOAT:
    glVertexAttribPointer(index, componentCount, type,
                          normalized ? GL_TRUE : GL_FALSE, stride, ptr);
    break;

  case AttributeType::INTEGER:
    glVertexAttribIPointer(index, componentCount, type, stride, ptr);
    break;

  case AttributeType::DOUBLE:
    glVertexAttribLPointer(index, componentCount, type, stride, ptr);
    break;
  }

  glEnableVertexAttribArray(index);
}

void VAO::loadElementBuffer(size_t dataSize, const void *data) {
  if (!m_vao || dataSize == 0 || !data) {
    LOGE("Invalid element buffer");
    return;
  }

  bind();

  m_ebo.allocate(dataSize, const_cast<void *>(data));
  m_hasEBO = true;
}
