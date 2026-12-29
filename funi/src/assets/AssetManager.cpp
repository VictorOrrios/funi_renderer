#include <funi/assets/AssetManager.hpp>

void AssetManager::destroy() {
  m_meshes.clear();
  m_images.clear();
  m_envmaps.clear();
  m_materials.clear();
}

Handle<Image> loadImage(std::string path);

Handle<EnvMap> loadEnvMap(std::string path);

Handle<Material> AssetManager::createMaterial() {
  return m_materials.emplace();
}
