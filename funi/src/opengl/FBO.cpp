#include <funi/opengl/FBO.hpp>

#include <utility>

// Lifetime ----------------
FBO::FBO(uint width, uint height) : m_width(width), m_height(height) {
  glGenFramebuffers(1, &m_handle);
}

FBO::~FBO() { destroy(); }

FBO::FBO(FBO &&other) noexcept { moveFrom(std::move(other)); }

FBO &FBO::operator=(FBO &&other) noexcept {
  if (this != &other) {
    destroy();
    moveFrom(std::move(other));
  }

  return *this;
}

void FBO::destroy() {
  if (m_handle) {
    glDeleteFramebuffers(1, &m_handle);
    m_handle = 0;
  }

  m_ownedTextures.clear();
  m_width = 0;
  m_height = 0;
}

// Binding ----------------
void FBO::bind() const { glBindFramebuffer(GL_FRAMEBUFFER, m_handle); }

void FBO::unbind() const { glBindFramebuffer(GL_FRAMEBUFFER, 0); }

// Getters ----------------
GLuint FBO::getNativeHandle() const { return m_handle; }

bool FBO::isComplete() const {
  bind();
  return glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
}

// Operations ----------------
bool FBO::resizeOwnedTextures(uint width, uint height) {
  for (auto &t : m_ownedTextures) {
    if (!t.second.resize(width, height)) {
      LOGE("Error while resizing FBO")
      return false;
    }
  }

  m_width = width;
  m_height = height;
  return true;
}

// Attachment ----------------
bool FBO::attachColor(uint attachmentIdx, GLuint texture) {
  bind();
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + attachmentIdx,
                         GL_TEXTURE_2D, texture, 0);
  return true;
}

bool FBO::attachDepth(GLuint texture) {
  bind();
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D,
                         texture, 0);
  return true;
}

bool FBO::createColorAttachment(uint attachmentIdx, GLenum format) {
  if (attachmentIdx < 0) {
    LOGE("attachmentIdx must be > 0")
    return false;
  }

  GLuint handle;
  if (!createInternalTexture(attachmentIdx, format, handle))
    return false;

  return attachColor(attachmentIdx, handle);
}

bool FBO::createDepthAttachment(GLenum format) {
  GLuint handle;
  if (!createInternalTexture(-1, format, handle))
    return false;

  return attachDepth(handle);
}

// Internal Lifetime ----------------
void FBO::moveFrom(FBO &&other) noexcept {
  m_handle = std::exchange(other.m_handle, 0);
  m_width = std::exchange(other.m_width, 0);
  m_height = std::exchange(other.m_height, 0);
  m_ownedTextures = std::move(other.m_ownedTextures);
}

// Internal textures ----------------
bool FBO::createInternalTexture(uint attachmentIdx, GLenum format,
                                GLuint &handle) {
  if (m_ownedTextures.count(attachmentIdx) > 0) {
    LOGE("Tried creating an attachment that was already created and bound")
    return false;
  }

  const TextureDesc desc = {
      .target = GL_TEXTURE_2D,
      .format = format,
      .width = m_width,
      .height = m_height,
      .layers = 1,
  };

  auto [it, inserted] = m_ownedTextures.emplace(attachmentIdx, Texture(desc));

  if (!it->second.allocate()) {
    m_ownedTextures.erase(it);
    LOGE("Error while allocating texture of FBO")
    return false;
  }

  handle = it->second.getNativeHandle();

  return true;
}
