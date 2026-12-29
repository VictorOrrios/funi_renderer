#include <funi/opengl/ComputePipeline.hpp>

void ComputePipeline::destroy() {
  if (m_handle) {
    glDeleteProgram(m_handle);
    m_handle = 0;
  }

  if (m_shader) {
    glDetachShader(m_handle, m_shader);
    glDeleteShader(m_shader);
    m_shader = 0;
  }

  m_bindingRegister.clear();

  m_shaderName.clear();
}

bool ComputePipeline::createShaders(const char *shaderName) {
  m_shader = CreateShader(shaderName, GL_COMPUTE_SHADER);

  if (!m_shader) {
    LOGE("Failed to compile pipeline shader");
    return false;
  }

  glAttachShader(m_handle, m_shader);

  return true;
}
