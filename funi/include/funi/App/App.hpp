#pragma once

#include <funi/core/Logger.hpp>
#include <funi/renderer/WindowContext.hpp>

#include <glad/gl.h>

class App {
public:
  bool init(WindowContext *window, GLADloadfunc loadFunc) {
    m_window = window;

    if (gladLoadGL(loadFunc) == 0) {
       LOGE("Error: could not load the OpenGL functions")
       exit(-1);
     }

     const GLubyte *oglVersion = glGetString(GL_VERSION);
     LOGD("This system supports OpenGL Version: {}",(char*)oglVersion)

    return true;
  }

  void destroy(){}

  void run() {
    while (!m_window->shouldClose()) {
      m_window->pollEvents();

      m_window->swapBuffers();
    }
  }

private:
  WindowContext *m_window;
};
