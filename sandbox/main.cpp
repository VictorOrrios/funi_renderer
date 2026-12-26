#include "GLFWContext.hpp"

#include <cstddef>
#include <funi/funi.hpp>

#define SCREEN_SIZE 500, 500

GLFWwindow *window = NULL;


int main() {
  Logger::init();
  LOGI("Hello World!!!!\n")

  GLFWContext context;
  context.initialize(SCREEN_SIZE, "funi renderer");

  while(!context.shouldClose()){
      context.pollEvents();

      context.swapBuffers();
  }

}

void resizeFunc(GLFWwindow *w, int width, int height){}
void keyboardFunc(GLFWwindow *w, unsigned int codepoint){}
void mouseFunc(GLFWwindow *w, int button, int action, int mods){}
