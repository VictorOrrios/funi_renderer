#pragma once

#include <algorithm>
#include <cstdint>
#include <funi/core/Logger.hpp>
#include <glad/gl.h>
#include <string>
#include <vector>

struct VertexAttribute {
  std::string name;
  GLenum type;
  uint32_t location;
  uint32_t offset;
};

const uint8_t VERTEX_STRIDE = 176;
const std::vector<VertexAttribute> VERTEX_LAYOUT = {
    {{"inPos", GL_FLOAT_VEC3, 0, 0},
     {"inNormal", GL_FLOAT_VEC3, 1, 12},
     {"inTangent", GL_FLOAT_VEC3, 2, 24},
     {"inTexCoord", GL_FLOAT_VEC2, 3, 36},
     {"inModelMat", GL_FLOAT_MAT4, 4, 44},
     {"inNormalMat", GL_FLOAT_MAT4, 8, 108},
     {"inMaterialIdx", GL_UNSIGNED_INT, 12, 172}}};

bool ValidateVertexLayout(GLuint program,
                          const std::vector<VertexAttribute> &layout);
