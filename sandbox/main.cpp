#include "GLFWContext.hpp"
#include "funi/assets/AssetManager.hpp"
#include "funi/renderer/ResourceManager.hpp"
#include <funi/funi.hpp>

#define SCREEN_SIZE 500, 500

int main() {
  Logger::init();
  LOGI("Hello World!!!!\n")



  GLFWContext context;
  GLADloadfunc gladfunc;
  context.initialize(SCREEN_SIZE, "funi renderer",gladfunc);

  App app;
  app.init(&context,gladfunc);

  glEnable(GL_DEBUG_OUTPUT);
  glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);

  glDebugMessageCallback(
      [](GLenum source,
         GLenum type,
         GLuint id,
         GLenum severity,
         GLsizei length,
         const GLchar* message,
         const void* userParam)
      {
          LOGE("OpenGL Debug: %s", message);
      },
      nullptr
  );

  LOGI("RM init")
  ResourceManager rm;
  LOGI("AM init")
  AssetManager am(&rm);

  std::string path = "assets/CoffeeCart_01_1k/CoffeeCart_01_1k.gltf";
  std::vector<Handle<Mesh>> meshes;
  std::vector<Handle<Material>> materials;
  am.loadMesh(path,meshes,materials);

  LOGI("APP run")
  app.run();

  LOGI("AM destroy")
  am.destroy();
  LOGI("RM destroy")
  rm.destroy();
  LOGI("APP destroy")
  app.destroy();

  LOGI("Context shutdown")
  context.shutdown();
}
