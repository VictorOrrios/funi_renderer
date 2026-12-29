#pragma once

#include "funi/opengl/Bindings.hpp"
#include <funi/core/Logger.hpp>
#include <funi/opengl/Shader.hpp>

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <map>
#include <string>
#include <utility>

class RasterPipeline {
public:
  // Lifetime ----------------
  RasterPipeline(const char *vname, const char *fname)
      : m_vName(vname ? vname : ""), m_fName(fname ? fname : "") {

    m_handle = glCreateProgram();

    if (!m_handle || !link(m_vName.c_str(), m_fName.c_str())) {
      LOGE("Failed to create raster pipeline");
      destroy();
    }
  }

  ~RasterPipeline() { destroy(); }

  RasterPipeline(const RasterPipeline &) = delete;
  RasterPipeline &operator=(const RasterPipeline &) = delete;
  RasterPipeline(RasterPipeline &&other) noexcept {
    moveFrom(std::move(other));
  }

  RasterPipeline &operator=(RasterPipeline &&other) noexcept {
    if (this != &other) {
      destroy();
      moveFrom(std::move(other));
    }

    return *this;
  }

  void destroy();

  // Binding ----------------
  void use() const;

  template <typename T>
  void SetUniform(const std::string &name, const T &value);

  // Getters ----------------
  GLuint getNativeHandle() const { return m_handle; }

private:
  // Program creation ----------------
  bool link(const char *vname, const char *fname);

  // Uniforms ----------------
  GLint GetUniformLocation(const std::string &name);

  template <typename T> void SetUniform(GLint location, const T &value);

  // Internal Lifetime ----------------
  void moveFrom(RasterPipeline &&other) noexcept {
    m_handle = std::exchange(other.m_handle, 0);
    m_vShader = std::exchange(other.m_vShader, 0);
    m_fShader = std::exchange(other.m_fShader, 0);

    m_vName = std::move(other.m_vName);
    m_fName = std::move(other.m_fName);

    m_bindingRegister = std::move(other.m_bindingRegister);

    other.m_bindingRegister.clear();
    other.m_vName.clear();
    other.m_fName.clear();
  }

private:
  GLuint m_handle = 0;
  GLuint m_vShader = 0;
  GLuint m_fShader = 0;

  std::map<std::string, GLint> m_bindingRegister;

  std::string m_vName;
  std::string m_fName;
};
