#include <funi/opengl/Texture.hpp>

bool Texture::allocate() {
  if (!m_handle || m_allocated || m_desc.width == 0 || m_desc.height == 0 ||
      m_desc.mipLevels == 0) {
    LOGE("Invalid texture allocation");
    return false;
  }

  if (m_desc.target == GL_TEXTURE_2D_ARRAY && m_desc.layers == 0) {
    LOGE("Invalid texture array layers");
    return false;
  }

  glBindTexture(m_desc.target, m_handle);

  switch (m_desc.target) {
  case GL_TEXTURE_2D:
    glTexStorage2D(m_desc.target, m_desc.mipLevels, m_desc.format, m_desc.width,
                   m_desc.height);
    break;

  case GL_TEXTURE_2D_ARRAY:
    glTexStorage3D(m_desc.target, m_desc.mipLevels, m_desc.format, m_desc.width,
                   m_desc.height, m_desc.layers);
    break;

  default:
    LOGE("Unsuported target");
    return false;
  }

  m_allocated = true;
  return true;
}

bool Texture::upload(const void *data, GLenum type, uint32_t level) {
  if (!m_handle || !m_allocated || !data || level >= m_desc.mipLevels) {
    LOGE("Invalid texture upload");
    return false;
  }

  const uint32_t width = std::max(1u, m_desc.width >> level);

  const uint32_t height = std::max(1u, m_desc.height >> level);

  glBindTexture(m_desc.target, m_handle);

  GLenum externalFormat = getLUTFormatInfo(m_desc.format).baseInternalFormat;

  if (m_desc.target == GL_TEXTURE_2D) {
    glTexSubImage2D(GL_TEXTURE_2D, level, 0, 0, width, height, externalFormat,
                    type, data);
  } else if (m_desc.target == GL_TEXTURE_2D_ARRAY) {
    glTexSubImage3D(GL_TEXTURE_2D_ARRAY, level, 0, 0, 0, width, height,
                    m_desc.layers, externalFormat, type, data);
  } else {
    LOGE("Unsuported target");
    return false;
  }

  return true;
}

bool Texture::generateMipMaps() {
  if (!m_handle || !m_allocated || m_desc.mipLevels <= 1) {
    LOGE("Invalid cubemap mipmap generation");
    return false;
  }

  glBindTexture(m_desc.target, m_handle);
  glGenerateMipmap(m_desc.target);

  return true;
}
