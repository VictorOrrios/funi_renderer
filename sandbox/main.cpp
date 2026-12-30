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

  ResourceManager rm;
  AssetManager am(&rm);
  std::string path = "assets/CoffeeCart_01_1k/CoffeeCart_01_1k.gltf";
  std::vector<Handle<Mesh>> meshes;
  std::vector<Handle<Material>> materials;
  am.loadMesh(path,meshes,materials);

  app.run();

  am.destroy();
  rm.destroy();
  app.destroy();

  context.shutdown();
}
