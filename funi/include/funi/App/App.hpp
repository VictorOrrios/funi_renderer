#pragma once

#include <funi/renderer/WindowContext.hpp>

class App {
public:
  bool init(WindowContext *window) {
    m_window = window;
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
