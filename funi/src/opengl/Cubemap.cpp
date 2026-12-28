#include <funi/opengl/Cubemap.hpp>

bool Cubemap::allocate() {
  if (!m_handle || m_allocated || m_desc.width == 0 || m_desc.mipLevels == 0) {
    LOGE("Invalid cubemap allocation");
    return false;
  }

  glBindTexture(GL_TEXTURE_CUBE_MAP, m_handle);

  glTexStorage2D(GL_TEXTURE_CUBE_MAP, m_desc.mipLevels, m_desc.format,
                 m_desc.width, m_desc.width);

  m_allocated = true;
  return true;
}

bool Cubemap::upload(CubemapFace face, const void *data, GLenum type,
                     uint32_t level) {
  if (!m_handle || !m_allocated || !data || level >= m_desc.mipLevels) {
    LOGE("Invalid cubemap upload");
    return false;
  }

  const uint32_t size = std::max(1u, m_desc.width >> level);

  const GLenum externalFormat =
      getLUTFormatInfo(m_desc.format).baseInternalFormat;

  glBindTexture(GL_TEXTURE_CUBE_MAP, m_handle);

  glTexSubImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + static_cast<GLenum>(face),
                  level, 0, 0, size, size, externalFormat, type, data);

  return true;
}

bool Cubemap::generateMipMaps() {
  if (!m_handle || !m_allocated || m_desc.mipLevels <= 1) {
    LOGE("Invalid cubemap mipmap generation");
    return false;
  }

  glBindTexture(GL_TEXTURE_CUBE_MAP, m_handle);
  glGenerateMipmap(GL_TEXTURE_CUBE_MAP);

  return true;
}
