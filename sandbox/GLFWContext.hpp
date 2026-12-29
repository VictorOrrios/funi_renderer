#pragma once

#include <cstddef>
#include <cstdint>
#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <funi/core/Logger.hpp>
#include <funi/renderer/WindowContext.hpp>

class GLFWContext : public WindowContext {
private:
  GLFWwindow *window = nullptr;

public:
  ~GLFWContext() override { shutdown(); }

  bool initialize(int width, int height, const std::string &title, GLADloadfunc& loadFunc) override {

    if (!glfwInit())
      return false;

    const int versions[][2] = {{4, 6}, {4, 3}, {3, 3}};

    for (const auto &version : versions) {
      glfwDefaultWindowHints();

      glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, version[0]);
      glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, version[1]);

      glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

      glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
      glfwWindowHint(GLFW_DOUBLEBUFFER, GLFW_TRUE);
      glfwWindowHint(GLFW_DEPTH_BITS, 24);

      window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);

      if (window)
        break;
    }

    if (!window) {
      glfwTerminate();
      return false;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    loadFunc = glfwGetProcAddress;

    setInputCallbacks();

    return true;
  }

  void shutdown() override {
    if (window) {
      glfwDestroyWindow(window);
      window = nullptr;
    }

    glfwTerminate();
  }

  bool shouldClose() const override { return glfwWindowShouldClose(window); }

  void pollEvents() override { glfwPollEvents(); }

  void swapBuffers() override { glfwSwapBuffers(window); }

  void getFramebufferSize(int &width, int &height) const override {
    glfwGetFramebufferSize(window, &width, &height);
  }

  void makeCurrent() override { glfwMakeContextCurrent(window); }

  void *getNativeHandle() const override { return window; }

  void setInputCallbacks() override {
    glfwSetWindowUserPointer(window, this);

    glfwSetKeyCallback(window, keyCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetCursorPosCallback(window, cursorPositionCallback);
    glfwSetScrollCallback(window, scrollCallback);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetCharCallback(window, charCallback);
  }

private:
  static void keyCallback(GLFWwindow *window, int key, int scancode, int action,
                          int mods) {

    auto *context =
        static_cast<GLFWContext *>(glfwGetWindowUserPointer(window));

    if (!context)
      return;

    context->onKey(key, scancode, action, mods);
  }

  static void mouseButtonCallback(GLFWwindow *window, int button, int action,
                                  int mods) {

    auto *context =
        static_cast<GLFWContext *>(glfwGetWindowUserPointer(window));

    if (!context)
      return;

    context->onMouseButton(button, action, mods);
  }

  static void cursorPositionCallback(GLFWwindow *window, double x, double y) {

    auto *context =
        static_cast<GLFWContext *>(glfwGetWindowUserPointer(window));

    if (!context)
      return;

    context->onCursorPosition(x, y);
  }

  static void scrollCallback(GLFWwindow *window, double x, double y) {

    auto *context =
        static_cast<GLFWContext *>(glfwGetWindowUserPointer(window));

    if (!context)
      return;

    context->onScroll(x, y);
  }

  static void framebufferSizeCallback(GLFWwindow *window, int width,
                                      int height) {

    auto *context =
        static_cast<GLFWContext *>(glfwGetWindowUserPointer(window));

    if (!context)
      return;

    context->onFramebufferResize(width, height);
  }

  static void charCallback(GLFWwindow *window, unsigned int codepoint) {

    auto *context =
        static_cast<GLFWContext *>(glfwGetWindowUserPointer(window));

    if (!context)
      return;

    context->onCharacter(codepoint);
  }

protected:
  virtual void onKey(int key, int scancode, int action, int mods) {}
  virtual void onMouseButton(int button, int action, int mods) {}
  virtual void onCursorPosition(double x, double y) {}
  virtual void onScroll(double x, double y) {}
  virtual void onFramebufferResize(int width, int height) {}
  virtual void onCharacter(unsigned int codepoint) {}
};
