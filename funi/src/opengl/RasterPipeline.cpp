#include <funi/opengl/RasterPipeline.hpp>

void RasterPipeline::destroy() {
  if (m_handle) {
    glDeleteProgram(m_handle);
    m_handle = 0;
  }

  if (m_vShader) {
    glDetachShader(m_handle, m_vShader);
    glDeleteShader(m_vShader);
    m_vShader = 0;
  }

  if (m_fShader) {
    glDetachShader(m_handle, m_fShader);
    glDeleteShader(m_fShader);
    m_fShader = 0;
  }

  m_bindingRegister.clear();

  m_vName.clear();
  m_fName.clear();
}

bool RasterPipeline::createShaders(const char *vname, const char *fname) {
  m_vShader = CreateShader(vname, GL_VERTEX_SHADER);
  m_fShader = CreateShader(fname, GL_FRAGMENT_SHADER);

  if (!m_vShader || !m_fShader) {
    LOGE("Failed to compile pipeline shaders");
    return false;
  }

  glAttachShader(m_handle, m_vShader);
  glAttachShader(m_handle, m_fShader);

  return true;
}
