#include <cassert>
#include <filesystem>
#include <funi/assets/AssetManager.hpp>

AssetManager::AssetManager(ResourceManager *resourceManager)
    : m_resources(resourceManager) {

  m_vao = m_resources->createVAO();

  m_meshInfoB = resourceManager->createBuffer(
      GL_UNIFORM_BUFFER, GL_DYNAMIC_DRAW, GL_MAP_WRITE_BIT);
  m_materialB = resourceManager->createBuffer(
      GL_UNIFORM_BUFFER, GL_DYNAMIC_DRAW, GL_MAP_WRITE_BIT);


  resourceManager->get(m_meshInfoB)
      .allocate(sizeof(GPU_MeshInfo) * MAX_ASSETS_MESH);
  resourceManager->get(m_materialB)
      .allocate(sizeof(GPU_Material) * MAX_ASSET_MATERIALS);
}

void AssetManager::destroy() {
  m_meshes.clear();
  m_images.clear();
  m_envmaps.clear();
  m_materials.clear();

  m_vertexAllocator.clear();
  m_indexAllocator.clear();

  m_dirtyMeshInfo.clear();
  m_dirtyMaterials.clear();

  m_resources = nullptr;
}

Handle<EnvMap> loadEnvMap(std::string path) {
  LOGE("loadEnvMap TODO")
  return {};
}

Handle<Material> AssetManager::createMaterial() {
  return m_materials.emplace();
}

Handle<Image> AssetManager::loadImage(std::string path, ImageType type) {
  stbi_set_flip_vertically_on_load(1);

  GLenum format;
  int desiredChannels;

  switch (type) {
  case IMAGE_ALBEDO:
  case IMAGE_EMISSION:
    format = GL_SRGB8;
    desiredChannels = 3;
    break;

  case IMAGE_NORMAL:
  case IMAGE_ARM:
    format = GL_RGB8;
    desiredChannels = 3;
    break;

  case IMAGE_ROUGHNESS:
  case IMAGE_METALNESS:
  case IMAGE_AO:
    format = GL_R8;
    desiredChannels = 1;
    break;

  case IMAGE_GENERIC_RGBA8:
  default:
    format = GL_RGBA8;
    desiredChannels = 4;
    break;
  }

  int width = 0, height = 0;
  unsigned char *img =
      stbi_load(path.c_str(), &width, &height, nullptr, desiredChannels);

  if (!img) {
    LOGE("Error loading image {}: {}, type: {}", path, stbi_failure_reason(),
         static_cast<int>(type));
    return {};
  }

  auto textureHandle = m_resources->createTexture({
      .format = format,
      .width = static_cast<uint32_t>(width),
      .height = static_cast<uint32_t>(height),
  });

  Image imageAsset = {.name = std::filesystem::path(path).stem().string(),
                      .path = path,
                      .type = type,
                      .texture = textureHandle};

  LOGD("Image loaded: {}", imageAsset.name);

  auto imageHandle = m_images.emplace(imageAsset);
  stbi_image_free(img);
  return imageHandle;
}
