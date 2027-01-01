#include <funi/opengl/Buffer.hpp>

void Buffer::destroy() {
  if (!m_handle)
    return;

  if (m_mapped) {
    bind();
    glUnmapBuffer(m_target);
  }

  glDeleteBuffers(1, &m_handle);

  m_handle = 0;
  m_size = 0;
  m_allocated = false;
  m_mapped = false;
}

bool Buffer::allocate(size_t size, const void *data) {
  if (!m_handle || m_allocated || size == 0) {
    LOGE("Invalid buffer allocation");
    return false;
  }

  bind();

  if (m_immutable) {
    glBufferStorage(m_target, static_cast<GLsizeiptr>(size), data,
                    m_storageFlags);
  } else {
    glBufferData(m_target, static_cast<GLsizeiptr>(size), data, m_usage);
  }

  m_size = size;
  m_allocated = true;

  return true;
}

bool Buffer::resize(size_t newSize) {
  if (!m_handle || !m_allocated || m_mapped || newSize == 0) {
    LOGE("Invalid buffer resize");
    return false;
  }

  if (newSize == m_size)
    return true;

  GLuint newHandle = 0;
  glGenBuffers(1, &newHandle);

  if (!newHandle) {
    LOGE("Failed to create replacement buffer");
    return false;
  }

  // Allocate new storage
  glBindBuffer(GL_COPY_WRITE_BUFFER, newHandle);

  if (m_immutable) {
    glBufferStorage(
        GL_COPY_WRITE_BUFFER,
        static_cast<GLsizeiptr>(newSize),
        nullptr,
        m_storageFlags
    );
  } else {
    glBufferData(
        GL_COPY_WRITE_BUFFER,
        static_cast<GLsizeiptr>(newSize),
        nullptr,
        m_usage
    );
  }

  // Copy old data into the new buffer
  const size_t copySize = std::min(m_size, newSize);

  glBindBuffer(GL_COPY_READ_BUFFER, m_handle);

  glCopyBufferSubData(
      GL_COPY_READ_BUFFER,
      GL_COPY_WRITE_BUFFER,
      0,
      0,
      static_cast<GLsizeiptr>(copySize)
  );

  // Replace old buffer
  GLuint oldHandle = m_handle;

  m_handle = newHandle;
  m_size = newSize;

  glDeleteBuffers(1, &oldHandle);

  return true;
}

bool Buffer::upload(size_t size, const void *data, size_t offset) {
  if (!data) {
    LOGE("Empty data pointer");
    return false;
  }

  if (!(m_mapFlags & GL_MAP_WRITE_BIT)) {
    LOGE("Buffer does not allow write mapping");
    return false;
  }

  void *ptr =
      mapRange(offset, size, GL_MAP_WRITE_BIT | GL_MAP_INVALIDATE_RANGE_BIT);

  if (!ptr)
    return false;

  std::memcpy(ptr, data, size);

  unmap();

  return true;
}

void Buffer::unmap() {
  if (!m_mapped)
    LOGW("Buffer is not mapped");

  bind();

  bool valid = glUnmapBuffer(m_target) == GL_TRUE;
  m_mapped = false;
}

void *Buffer::mapRange(size_t offset, size_t size, GLbitfield flags) {
  if (!m_allocated || m_mapped || size == 0) {
    LOGE("Invalid buffer mapping");
    return nullptr;
  }

  if (offset > m_size || size > m_size - offset) {
    LOGE("Buffer mapping out of bounds");
    return nullptr;
  }

  GLbitfield access = flags & (GL_MAP_READ_BIT | GL_MAP_WRITE_BIT);

  if (!access || (m_immutable && (access & ~m_storageFlags))) {
    LOGE("Invalid buffer mapping permissions");
    return nullptr;
  }

  bind();

  void *ptr = glMapBufferRange(m_target, static_cast<GLintptr>(offset),
                               static_cast<GLsizeiptr>(size), flags);

  if (!ptr) {
    LOGE("Failed to map buffer");
    return nullptr;
  }

  m_mapped = true;

  return ptr;
}
