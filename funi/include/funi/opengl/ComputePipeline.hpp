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

class ComputePipeline : public Pipeline {
public:
  // Lifetime ----------------
  ComputePipeline(const char *shaderName)
      : m_shaderName(shaderName ? shaderName : "") {

    m_handle = glCreateProgram();

    if (!m_handle || !createShaders(shaderName) || !link()) {
      LOGE("Failed to create raster pipeline");
      destroy();
    }

    if (!ValidateVertexLayout(m_handle, VERTEX_LAYOUT)) {
      LOGE("Vertex layout validation failed");
      destroy();
    }
  }

  ComputePipeline(ComputePipeline &&other) noexcept
      : Pipeline(std::move(other)) {
    moveComputeFrom(std::move(other));
  }

  ComputePipeline &operator=(ComputePipeline &&other) noexcept {
    if (this != &other) {
      Pipeline::operator=(std::move(other));
      moveComputeFrom(std::move(other));
    }

    return *this;
  }

  void destroy() override;

private:
  // Program creation ----------------
  bool createShaders(const char *shaderName);

  // Internal Lifetime ----------------
  void moveComputeFrom(ComputePipeline &&other) noexcept {
    m_shader = std::exchange(other.m_shader, 0);

    m_shaderName = std::move(other.m_shaderName);

    other.m_shaderName.clear();
  }

private:
  GLuint m_shader = 0;

  std::string m_shaderName;
};
