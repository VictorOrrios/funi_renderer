#include <funi/opengl/RasterPipeline.hpp>

void RasterPipeline::destroy() {
  if (m_handle) {
    glDeleteProgram(m_handle);
    m_handle = 0;
  }

  if (m_vShader) {
    glDeleteShader(m_vShader);
    m_vShader = 0;
  }

  if (m_fShader) {
    glDeleteShader(m_fShader);
    m_fShader = 0;
  }

  m_bindingRegister.clear();

  m_vName.clear();
  m_fName.clear();
}

void RasterPipeline::use() const {
  if (m_handle)
    glUseProgram(m_handle);
}

template <typename T>
void RasterPipeline::SetUniform(const std::string &name, const T &value) {
  if (!m_handle)
    return;

  GLint location = GetUniformLocation(name);

  if (location == -1)
    return;

  SetUniform<T>(location, value);
}

bool RasterPipeline::link(const char *vname, const char *fname) {
  m_vShader = CreateShader(vname, GL_VERTEX_SHADER);
  m_fShader = CreateShader(fname, GL_FRAGMENT_SHADER);

  if (!m_vShader || !m_fShader) {
    LOGE("Failed to compile pipeline shaders");
    return false;
  }

  glAttachShader(m_handle, m_vShader);
  glAttachShader(m_handle, m_fShader);

  glLinkProgram(m_handle);

  GLint linked = GL_FALSE;
  glGetProgramiv(m_handle, GL_LINK_STATUS, &linked);

  if (!linked) {
    GLint logLen = 0;
    glGetProgramiv(m_handle, GL_INFO_LOG_LENGTH, &logLen);

    std::string log(logLen > 0 ? logLen : 1, '\0');

    glGetProgramInfoLog(m_handle, static_cast<GLsizei>(log.size()), nullptr,
                        log.data());

    LOGE("Link error: {}", log.c_str());

    return false;
  }

  glDetachShader(m_handle, m_vShader);
  glDetachShader(m_handle, m_fShader);

  glDeleteShader(m_vShader);
  glDeleteShader(m_fShader);

  m_vShader = 0;
  m_fShader = 0;

  // Validate vertex layout.
  if (!ValidateVertexLayout(m_handle, VERTEX_LAYOUT)) {
    LOGE("Vertex layout validation failed");
    return false;
  }

  return true;
}

GLint RasterPipeline::GetUniformLocation(const std::string &name) {
  auto it = m_bindingRegister.find(name);

  if (it != m_bindingRegister.end())
    return it->second;

  GLint location = glGetUniformLocation(m_handle, name.c_str());

  m_bindingRegister.emplace(name, location);

  return location;
}

template <typename T>
void RasterPipeline::SetUniform(GLint location, const T &value) {

  if (location == -1)
    return;

  if constexpr (std::is_same_v<T, bool>)
    glUniform1i(location, value);

  else if constexpr (std::is_same_v<T, int>)
    glUniform1i(location, value);

  else if constexpr (std::is_same_v<T, unsigned int>)
    glUniform1ui(location, value);

  else if constexpr (std::is_same_v<T, float>)
    glUniform1f(location, value);

  else if constexpr (std::is_same_v<T, glm::vec2>)
    glUniform2fv(location, 1, glm::value_ptr(value));

  else if constexpr (std::is_same_v<T, glm::vec3>)
    glUniform3fv(location, 1, glm::value_ptr(value));

  else if constexpr (std::is_same_v<T, glm::vec4>)
    glUniform4fv(location, 1, glm::value_ptr(value));

  else if constexpr (std::is_same_v<T, glm::ivec2>)
    glUniform2iv(location, 1, glm::value_ptr(value));

  else if constexpr (std::is_same_v<T, glm::ivec3>)
    glUniform3iv(location, 1, glm::value_ptr(value));

  else if constexpr (std::is_same_v<T, glm::ivec4>)
    glUniform4iv(location, 1, glm::value_ptr(value));

  else if constexpr (std::is_same_v<T, glm::uvec2>)
    glUniform2uiv(location, 1, glm::value_ptr(value));

  else if constexpr (std::is_same_v<T, glm::uvec3>)
    glUniform3uiv(location, 1, glm::value_ptr(value));

  else if constexpr (std::is_same_v<T, glm::uvec4>)
    glUniform4uiv(location, 1, glm::value_ptr(value));

  else if constexpr (std::is_same_v<T, glm::mat3>)
    glUniformMatrix3fv(location, 1, GL_FALSE, glm::value_ptr(value));

  else if constexpr (std::is_same_v<T, glm::mat4>)
    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));

  else
    static_assert(!std::is_same_v<T, T>, "Unsupported uniform type");
}
