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

class Pipeline {
public:
  // Lifetime ----------------
  Pipeline(){}

  virtual ~Pipeline() { destroy(); }

  Pipeline(const Pipeline &) = delete;
  Pipeline &operator=(const Pipeline &) = delete;
  Pipeline(Pipeline &&other) noexcept { moveFrom(std::move(other)); }

  Pipeline &operator=(Pipeline &&other) noexcept {
    if (this != &other) {
      destroy();
      moveFrom(std::move(other));
    }

    return *this;
  }

  virtual void destroy();

  // Binding ----------------
  void use() const;

  template <typename T>
  void SetUniform(const std::string &name, const T &value);

  // Getters ----------------
  GLuint getNativeHandle() const { return m_handle; }

protected:
  // Program creation ----------------
  bool link();

  // Uniforms ----------------
  GLint GetUniformLocation(const std::string &name);

  template <typename T> void SetUniform(GLint location, const T &value);

  // Internal Lifetime ----------------
  void moveFrom(Pipeline &&other) noexcept {
    m_handle = std::exchange(other.m_handle, 0);
    m_bindingRegister = std::move(other.m_bindingRegister);
    other.m_bindingRegister.clear();
  }

protected:
  GLuint m_handle = 0;

  std::map<std::string, GLint> m_bindingRegister;
};
