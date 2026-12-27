#pragma once

#include <cstdint>
#include <funi/core/Logger.hpp>
#include <glad/gl.h>
#include <unordered_map>

struct FormatInfo {
  GLenum baseInternalFormat;
  uint8_t numComponents;
  uint8_t bytesPerComponent;
  uint8_t bytesPerTexel;
};

static constexpr FormatInfo INVALID_FORMAT = {0, 0, 0, 0};

inline const std::unordered_map<GLenum, FormatInfo> &formatLUT() {
  static const std::unordered_map<GLenum, FormatInfo> lut = {
      // -------- R --------
      {GL_R8, {GL_RED, 1, 1, 1}},
      {GL_R8_SNORM, {GL_RED, 1, 1, 1}},
      {GL_R16, {GL_RED, 1, 2, 2}},
      {GL_R16_SNORM, {GL_RED, 1, 2, 2}},
      {GL_R16F, {GL_RED, 1, 2, 2}},
      {GL_R32F, {GL_RED, 1, 4, 4}},
      {GL_R8I, {GL_RED_INTEGER, 1, 1, 1}},
      {GL_R8UI, {GL_RED_INTEGER, 1, 1, 1}},
      {GL_R16I, {GL_RED_INTEGER, 1, 2, 2}},
      {GL_R16UI, {GL_RED_INTEGER, 1, 2, 2}},
      {GL_R32I, {GL_RED_INTEGER, 1, 4, 4}},
      {GL_R32UI, {GL_RED_INTEGER, 1, 4, 4}},

      // -------- RG --------
      {GL_RG8, {GL_RG, 2, 1, 2}},
      {GL_RG8_SNORM, {GL_RG, 2, 1, 2}},
      {GL_RG16, {GL_RG, 2, 2, 4}},
      {GL_RG16_SNORM, {GL_RG, 2, 2, 4}},
      {GL_RG16F, {GL_RG, 2, 2, 4}},
      {GL_RG32F, {GL_RG, 2, 4, 8}},
      {GL_RG8I, {GL_RG_INTEGER, 2, 1, 2}},
      {GL_RG8UI, {GL_RG_INTEGER, 2, 1, 2}},
      {GL_RG16I, {GL_RG_INTEGER, 2, 2, 4}},
      {GL_RG16UI, {GL_RG_INTEGER, 2, 2, 4}},
      {GL_RG32I, {GL_RG_INTEGER, 2, 4, 8}},
      {GL_RG32UI, {GL_RG_INTEGER, 2, 4, 8}},

      // -------- RGB --------
      {GL_RGB8, {GL_RGB, 3, 1, 3}},
      {GL_RGB8_SNORM, {GL_RGB, 3, 1, 3}},
      {GL_RGB16, {GL_RGB, 3, 2, 6}},
      {GL_RGB16_SNORM, {GL_RGB, 3, 2, 6}},
      {GL_RGB16F, {GL_RGB, 3, 2, 6}},
      {GL_RGB32F, {GL_RGB, 3, 4, 12}},
      {GL_RGB8I, {GL_RGB_INTEGER, 3, 1, 3}},
      {GL_RGB8UI, {GL_RGB_INTEGER, 3, 1, 3}},
      {GL_RGB16I, {GL_RGB_INTEGER, 3, 2, 6}},
      {GL_RGB16UI, {GL_RGB_INTEGER, 3, 2, 6}},
      {GL_RGB32I, {GL_RGB_INTEGER, 3, 4, 12}},
      {GL_RGB32UI, {GL_RGB_INTEGER, 3, 4, 12}},
      {GL_R11F_G11F_B10F, {GL_RGB, 3, 0, 4}},
      {GL_RGB9_E5, {GL_RGB, 3, 0, 4}},

      // -------- RGBA --------
      {GL_RGBA8, {GL_RGBA, 4, 1, 4}},
      {GL_RGBA8_SNORM, {GL_RGBA, 4, 1, 4}},
      {GL_RGBA16, {GL_RGBA, 4, 2, 8}},
      {GL_RGBA16_SNORM, {GL_RGBA, 4, 2, 8}},
      {GL_RGBA16F, {GL_RGBA, 4, 2, 8}},
      {GL_RGBA32F, {GL_RGBA, 4, 4, 16}},
      {GL_RGBA8I, {GL_RGBA_INTEGER, 4, 1, 4}},
      {GL_RGBA8UI, {GL_RGBA_INTEGER, 4, 1, 4}},
      {GL_RGBA16I, {GL_RGBA_INTEGER, 4, 2, 8}},
      {GL_RGBA16UI, {GL_RGBA_INTEGER, 4, 2, 8}},
      {GL_RGBA32I, {GL_RGBA_INTEGER, 4, 4, 16}},
      {GL_RGBA32UI, {GL_RGBA_INTEGER, 4, 4, 16}},

      // -------- sRGB --------
      {GL_SRGB8, {GL_RGB, 3, 1, 3}},
      {GL_SRGB8_ALPHA8, {GL_RGBA, 4, 1, 4}},

      // -------- Packed --------
      {GL_RGB565, {GL_RGB, 3, 0, 2}},
      {GL_RGB5_A1, {GL_RGBA, 4, 0, 2}},
      {GL_RGBA4, {GL_RGBA, 4, 0, 2}},
      {GL_RGB10_A2, {GL_RGBA, 4, 0, 4}},
      {GL_RGB10_A2UI, {GL_RGBA_INTEGER, 4, 0, 4}},

      // -------- Depth --------
      {GL_DEPTH_COMPONENT16, {GL_DEPTH_COMPONENT, 1, 2, 2}},
      {GL_DEPTH_COMPONENT24, {GL_DEPTH_COMPONENT, 1, 3, 4}},
      {GL_DEPTH_COMPONENT32, {GL_DEPTH_COMPONENT, 1, 4, 4}},
      {GL_DEPTH_COMPONENT32F, {GL_DEPTH_COMPONENT, 1, 4, 4}},

      // -------- Depth + Stencil --------
      {GL_DEPTH24_STENCIL8, {GL_DEPTH_STENCIL, 2, 0, 4}},
      {GL_DEPTH32F_STENCIL8, {GL_DEPTH_STENCIL, 2, 4, 8}},

      // -------- Stencil --------
      {GL_STENCIL_INDEX8, {GL_STENCIL_INDEX, 1, 1, 1}},
  };
  return lut;
}

inline FormatInfo getFormatInfo(GLenum internalFormat) noexcept {
  const auto &lut = formatLUT();
  auto it = lut.find(internalFormat);
  return (it != lut.end()) ? it->second : INVALID_FORMAT;
}
