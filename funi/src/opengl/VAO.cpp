#include <funi/opengl/VAO.hpp>

// Lifetime ----------------
void VAO::destroy() {
  for (auto &entry : m_vertexBuffers)
    entry.second.destroy();

  m_vertexBuffers.clear();

  m_ebo.destroy();

  if (m_vao) {
    glDeleteVertexArrays(1, &m_vao);
    m_vao = 0;
  }

  m_hasEBO = false;
}

// Internal allocation ----------------
bool VAO::ensureCapacity(Buffer &buffer, size_t requiredSize) {
  const size_t maxSize =
      static_cast<size_t>(std::numeric_limits<GLsizeiptr>::max());

  if (requiredSize == 0 || requiredSize > maxSize) {
    LOGE("Invalid buffer capacity: {}", requiredSize);
    return false;
  }

  // Already enough capacity.
  if (buffer.isAllocated() && buffer.getSize() >= requiredSize)
    return true;

  const size_t currentSize = buffer.isAllocated() ? buffer.getSize() : 0;

  // Geometric growth to avoid resizing on every upload.
  size_t newSize;

  if (currentSize == 0) {
    newSize = 256;
  } else if (currentSize <= maxSize / 2) {
    newSize = currentSize * 2;
  } else {
    newSize = maxSize;
  }

  newSize = std::max(newSize, requiredSize);

  if (buffer.isAllocated())
    return buffer.resize(newSize);

  return buffer.allocate(newSize, nullptr);
}

// Vertex attributes ----------------
void VAO::loadVertexAttribute(GLuint index, GLint componentCount,
                              size_t dataSize, const void *data,
                              AttributeType attrType, GLenum type,
                              GLsizei stride, size_t attributeOffset,
                              bool normalized, size_t bufferOffset) {
  const size_t maxSize =
      static_cast<size_t>(std::numeric_limits<GLsizeiptr>::max());

  if (!m_vao || componentCount < 1 || componentCount > 4 || dataSize == 0 ||
      !data || attributeOffset >= maxSize || bufferOffset > maxSize ||
      dataSize > maxSize - bufferOffset) {

    LOGE(
        "Invalid vertex attribute. index: {}, componentCount: {}, dataSize: {}",
        index, componentCount, dataSize);

    return;
  }

  const size_t writeEnd = bufferOffset + dataSize;
  const size_t requiredSize = std::max(writeEnd, attributeOffset + 1);

  bind();

  auto it = m_vertexBuffers.find(index);
  if (it == m_vertexBuffers.end()) {
    // Create buffer if necesary
    it =
        m_vertexBuffers.emplace(index, Buffer(GL_ARRAY_BUFFER, GL_DYNAMIC_DRAW))
            .first;
  }

  Buffer &buffer = it->second;

  // Expand if necessary
  if (!ensureCapacity(buffer, requiredSize))
    return;

  if (!buffer.upload(dataSize, data, bufferOffset))
    return;

  // Rebind because resize() may have replaced the native handle.
  buffer.bind();

  const void *ptr = reinterpret_cast<const void *>(attributeOffset);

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

// Element buffer ----------------
void VAO::loadElementBuffer(size_t dataSize, const void *data,
                            size_t bufferOffset) {
  const size_t maxSize =
      static_cast<size_t>(std::numeric_limits<GLsizeiptr>::max());

  if (!m_vao || dataSize == 0 || !data || bufferOffset > maxSize ||
      dataSize > maxSize - bufferOffset) {

    LOGE("Invalid element buffer");
    return;
  }

  const size_t requiredSize = bufferOffset + dataSize;

  bind();

  // Expand if necessary
  if (!ensureCapacity(m_ebo, requiredSize))
    return;

  if (!m_ebo.upload(dataSize, data, bufferOffset))
    return;

  // Bind to VAO
  m_ebo.bind();

  m_hasEBO = true;
}
