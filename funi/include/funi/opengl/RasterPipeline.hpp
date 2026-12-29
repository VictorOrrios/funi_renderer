#pragma once

#include <funi/core/Logger.hpp>
#include <funi/opengl/Bindings.hpp>
#include <funi/opengl/Pipeline.hpp>
#include <funi/opengl/Shader.hpp>

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <string>
#include <utility>

class RasterPipeline : public Pipeline {
public:
  // Lifetime ----------------
  RasterPipeline(const char *vname, const char *fname, const std::vector<VertexAttribute> &vertexLayout)
      : m_vName(vname ? vname : ""), m_fName(fname ? fname : "") {

    m_handle = glCreateProgram();

    if (!m_handle || !createShaders(vname, fname) || !link()) {
      LOGE("Failed to create raster pipeline");
      destroy();
    }

    if (!ValidateVertexLayout(m_handle, vertexLayout)) {
      LOGE("Vertex layout validation failed");
      destroy();
    }
  }

  RasterPipeline(RasterPipeline &&other) noexcept : Pipeline(std::move(other)) {
    moveRasterFrom(std::move(other));
  }

  RasterPipeline &operator=(RasterPipeline &&other) noexcept {
    if (this != &other) {
      Pipeline::operator=(std::move(other));
      moveRasterFrom(std::move(other));
    }

    return *this;
  }

  void destroy() override;

private:
  // Program creation ----------------
  bool createShaders(const char *vname, const char *fname);

  // Internal Lifetime ----------------
  void moveRasterFrom(RasterPipeline &&other) noexcept {
    m_vShader = std::exchange(other.m_vShader, 0);
    m_fShader = std::exchange(other.m_fShader, 0);

    m_vName = std::move(other.m_vName);
    m_fName = std::move(other.m_fName);

    other.m_vName.clear();
    other.m_fName.clear();
  }

private:
  GLuint m_vShader = 0;
  GLuint m_fShader = 0;

  std::string m_vName;
  std::string m_fName;
};
