#include <funi/core/Logger.hpp>
#include <funi/opengl/Shader.hpp>

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

GLuint CreateShader(const char *fileName, GLenum shaderType) {
  std::ifstream file(fileName);
  if (!file.is_open()) {
    LOGE("Failed to open shader: {}", fileName)
    return 0;
  }

  std::stringstream stream;
  stream << file.rdbuf();

  std::string source = stream.str();
  const char *sourcePtr = source.c_str();

  GLuint shader = glCreateShader(shaderType);

  glShaderSource(shader, 1, &sourcePtr, nullptr);
  glCompileShader(shader);

  GLint success = GL_FALSE;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
  if (!success) {
    GLint logLength = 0;
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);

    std::string log(logLength, '\0');
    glGetShaderInfoLog(shader, logLength, nullptr, log.data());

    LOGE("Shader compilation failed ({}):{}", fileName, log)

    glDeleteShader(shader);
    return 0;
  }

  return shader;
}
