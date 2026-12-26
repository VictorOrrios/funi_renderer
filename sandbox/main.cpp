#include "GLFWContext.hpp"
#include <funi/funi.hpp>

#define SCREEN_SIZE 500, 500

int main() {
  Logger::init();
  LOGI("Hello World!!!!\n")

  GLFWContext context;
  context.initialize(SCREEN_SIZE, "funi renderer");

  App app;
  app.init(&context);

  app.run();

  app.destroy();
  context.shutdown();
}
