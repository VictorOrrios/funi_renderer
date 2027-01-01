
#pragma once

#include <funi/core/Logger.hpp>
#include <funi/opengl/Texture.hpp>

#include <glad/gl.h>
#include <map>

class FBO {
public:
  // Lifetime ----------------
  FBO(uint width, uint height);
  ~FBO();

  FBO(const FBO &) = delete;
  FBO &operator=(const FBO &) = delete;
  FBO(FBO &&other) noexcept;
  FBO &operator=(FBO &&other) noexcept;

  void destroy();

  // Binding ----------------
  void bind() const;
  void unbind() const;

  // Getters ----------------
  GLuint getNativeHandle() const;
  bool isComplete() const;

  // Operations ----------------
  bool resizeOwnedTextures(uint width, uint height);

  // Attachment ----------------
  bool attachColor(uint attachmentIdx, GLuint texture);
  bool attachDepth(GLuint texture);

  bool createColorAttachment(uint attachmentIdx, GLenum format);
  bool createDepthAttachment(GLenum format);

private:
  // Internal Lifetime ----------------
  void moveFrom(FBO &&other) noexcept;

  // Internal textures ----------------
  bool createInternalTexture(uint attachmentIdx, GLenum format, GLuint& handle);

private:
  GLuint m_handle = 0;
  uint m_width, m_height;

  std::map<int,Texture> m_ownedTextures;
};
