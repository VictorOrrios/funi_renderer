#include <funi/opengl/Bindings.hpp>
#include <algorithm>

bool ValidateVertexLayout(GLuint program,
                          const std::vector<VertexAttribute> &layout) {
  GLint count = 0;

  glGetProgramInterfaceiv(program, GL_PROGRAM_INPUT, GL_ACTIVE_RESOURCES,
                          &count);

  bool valid = true;

  for (GLint i = 0; i < count; ++i) {
    GLenum properties[] = {GL_TYPE, GL_LOCATION, GL_NAME_LENGTH};

    GLint values[3];

    glGetProgramResourceiv(program, GL_PROGRAM_INPUT, i, 3, properties, 3,
                           nullptr, values);

    GLenum shaderType = values[0];
    GLint shaderLocation = values[1];
    GLint nameLength = values[2];

    std::string name(nameLength, '\0');

    glGetProgramResourceName(program, GL_PROGRAM_INPUT, i, nameLength, nullptr,
                             name.data());

    // Remove null terminator
    if (!name.empty() && name.back() == '\0')
      name.pop_back();

    auto it = std::find_if(
        layout.begin(), layout.end(),
        [&](const VertexAttribute &attr) { return attr.name == name; });

    if (it == layout.end()) {
      LOGE("[VertexLayout] Missing attribute: {}", name)
      valid = false;
      continue;
    }

    if (it->type != shaderType) {
      LOGE("[VertexLayout] Type mismatch: {}", name)
      valid = false;
    }

    if (it->location != static_cast<uint32_t>(shaderLocation)) {
      LOGE("[VertexLayout] Location mismatch: {}", name)
      valid = false;
    }
  }

  return valid;
}
