#pragma once

#include <cstdint>
#include <glad/gl.h>

struct FormatInfo {
  GLenum baseInternalFormat;
  uint8_t numComponents;
  uint8_t bytesPerComponent;
  uint8_t bytesPerTexel;
};

static constexpr FormatInfo INVALID_FORMAT = {0, 0, 0, 0};

inline FormatInfo getLUTFormatInfo(GLenum internalFormat) noexcept {
  switch (internalFormat) {
  // -------- R --------
  case GL_R8:
    return {GL_RED, 1, 1, 1};
  case GL_R8_SNORM:
    return {GL_RED, 1, 1, 1};
  case GL_R16:
    return {GL_RED, 1, 2, 2};
  case GL_R16_SNORM:
    return {GL_RED, 1, 2, 2};
  case GL_R16F:
    return {GL_RED, 1, 2, 2};
  case GL_R32F:
    return {GL_RED, 1, 4, 4};
  case GL_R8I:
    return {GL_RED_INTEGER, 1, 1, 1};
  case GL_R8UI:
    return {GL_RED_INTEGER, 1, 1, 1};
  case GL_R16I:
    return {GL_RED_INTEGER, 1, 2, 2};
  case GL_R16UI:
    return {GL_RED_INTEGER, 1, 2, 2};
  case GL_R32I:
    return {GL_RED_INTEGER, 1, 4, 4};
  case GL_R32UI:
    return {GL_RED_INTEGER, 1, 4, 4};

  // -------- RG --------
  case GL_RG8:
    return {GL_RG, 2, 1, 2};
  case GL_RG8_SNORM:
    return {GL_RG, 2, 1, 2};
  case GL_RG16:
    return {GL_RG, 2, 2, 4};
  case GL_RG16_SNORM:
    return {GL_RG, 2, 2, 4};
  case GL_RG16F:
    return {GL_RG, 2, 2, 4};
  case GL_RG32F:
    return {GL_RG, 2, 4, 8};
  case GL_RG8I:
    return {GL_RG_INTEGER, 2, 1, 2};
  case GL_RG8UI:
    return {GL_RG_INTEGER, 2, 1, 2};
  case GL_RG16I:
    return {GL_RG_INTEGER, 2, 2, 4};
  case GL_RG16UI:
    return {GL_RG_INTEGER, 2, 2, 4};
  case GL_RG32I:
    return {GL_RG_INTEGER, 2, 4, 8};
  case GL_RG32UI:
    return {GL_RG_INTEGER, 2, 4, 8};

  // -------- RGB --------
  case GL_RGB8:
    return {GL_RGB, 3, 1, 3};
  case GL_RGB8_SNORM:
    return {GL_RGB, 3, 1, 3};
  case GL_RGB16:
    return {GL_RGB, 3, 2, 6};
  case GL_RGB16_SNORM:
    return {GL_RGB, 3, 2, 6};
  case GL_RGB16F:
    return {GL_RGB, 3, 2, 6};
  case GL_RGB32F:
    return {GL_RGB, 3, 4, 12};
  case GL_RGB8I:
    return {GL_RGB_INTEGER, 3, 1, 3};
  case GL_RGB8UI:
    return {GL_RGB_INTEGER, 3, 1, 3};
  case GL_RGB16I:
    return {GL_RGB_INTEGER, 3, 2, 6};
  case GL_RGB16UI:
    return {GL_RGB_INTEGER, 3, 2, 6};
  case GL_RGB32I:
    return {GL_RGB_INTEGER, 3, 4, 12};
  case GL_RGB32UI:
    return {GL_RGB_INTEGER, 3, 4, 12};
  case GL_R11F_G11F_B10F:
    return {GL_RGB, 3, 0, 4};
  case GL_RGB9_E5:
    return {GL_RGB, 3, 0, 4};

  // -------- RGBA --------
  case GL_RGBA8:
    return {GL_RGBA, 4, 1, 4};
  case GL_RGBA8_SNORM:
    return {GL_RGBA, 4, 1, 4};
  case GL_RGBA16:
    return {GL_RGBA, 4, 2, 8};
  case GL_RGBA16_SNORM:
    return {GL_RGBA, 4, 2, 8};
  case GL_RGBA16F:
    return {GL_RGBA, 4, 2, 8};
  case GL_RGBA32F:
    return {GL_RGBA, 4, 4, 16};
  case GL_RGBA8I:
    return {GL_RGBA_INTEGER, 4, 1, 4};
  case GL_RGBA8UI:
    return {GL_RGBA_INTEGER, 4, 1, 4};
  case GL_RGBA16I:
    return {GL_RGBA_INTEGER, 4, 2, 8};
  case GL_RGBA16UI:
    return {GL_RGBA_INTEGER, 4, 2, 8};
  case GL_RGBA32I:
    return {GL_RGBA_INTEGER, 4, 4, 16};
  case GL_RGBA32UI:
    return {GL_RGBA_INTEGER, 4, 4, 16};

  // -------- sRGB --------
  case GL_SRGB8:
    return {GL_RGB, 3, 1, 3};
  case GL_SRGB8_ALPHA8:
    return {GL_RGBA, 4, 1, 4};

  // -------- Packed --------
  case GL_RGB565:
    return {GL_RGB, 3, 0, 2};
  case GL_RGB5_A1:
    return {GL_RGBA, 4, 0, 2};
  case GL_RGBA4:
    return {GL_RGBA, 4, 0, 2};
  case GL_RGB10_A2:
    return {GL_RGBA, 4, 0, 4};
  case GL_RGB10_A2UI:
    return {GL_RGBA_INTEGER, 4, 0, 4};

  // -------- Depth --------
  case GL_DEPTH_COMPONENT16:
    return {GL_DEPTH_COMPONENT, 1, 2, 2};
  case GL_DEPTH_COMPONENT24:
    return {GL_DEPTH_COMPONENT, 1, 3, 4};
  case GL_DEPTH_COMPONENT32:
    return {GL_DEPTH_COMPONENT, 1, 4, 4};
  case GL_DEPTH_COMPONENT32F:
    return {GL_DEPTH_COMPONENT, 1, 4, 4};

  // -------- Depth + Stencil --------
  case GL_DEPTH24_STENCIL8:
    return {GL_DEPTH_STENCIL, 2, 0, 4};
  case GL_DEPTH32F_STENCIL8:
    return {GL_DEPTH_STENCIL, 2, 4, 8};

  // -------- Stencil --------
  case GL_STENCIL_INDEX8:
    return {GL_STENCIL_INDEX, 1, 1, 1};

  default:
    return INVALID_FORMAT;
  }
}
