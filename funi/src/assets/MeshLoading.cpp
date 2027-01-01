#include "funi/core/Logger.hpp"
#include <cstdint>
#include <funi/assets/AssetManager.hpp>
#include <funi/core/Handle.hpp>
#include <funi/opengl/VAO.hpp>

#include <cmath>
#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>

#include <assimp/Importer.hpp>
#include <assimp/material.h>
#include <assimp/postprocess.h>
#include <assimp/scene.h>

AABB calculateAABB(const aiMesh *mesh) {
  glm::vec3 minPos(INFINITY);
  glm::vec3 maxPos(-INFINITY);

  for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
    const auto &v = mesh->mVertices[i];
    glm::vec3 position(v.x, v.y, v.z);

    minPos = glm::min(minPos, position);
    maxPos = glm::max(maxPos, position);
  }

  return {minPos, maxPos};
}

bool AssetManager::loadMesh(std::string modelPath,
                            std::vector<Handle<Mesh>> &meshes,
                            std::vector<Handle<Material>> &materials) {
  Assimp::Importer importer;
  const aiScene *scene =
      importer.ReadFile(modelPath, aiProcessPreset_TargetRealtime_Quality |
                                       aiProcess_Triangulate);

  if (!scene || !scene->mRootNode ||
      (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE)) {
    LOGE(importer.GetErrorString());
    return false;
  }

  LOGI("{} loaded", modelPath);

  std::filesystem::path modelDirectory =
      std::filesystem::path(modelPath).parent_path();

  std::vector<Handle<Material>> assimpMaterials;
  std::unordered_map<std::string, Handle<Image>> externalImages;

  auto getHandle = [&](const std::filesystem::path &path, ImageType type) {
    auto key = path.lexically_normal().string();

    if (auto it = externalImages.find(key); it != externalImages.end())
      return it->second;

    auto handle = loadImage(key, type);
    externalImages.emplace(key, handle);
    return handle;
  };

  auto resolvePath = [&](const aiString &path) {
    return (modelDirectory / path.C_Str()).lexically_normal();
  };

  for (unsigned int i = 0; i < scene->mNumMaterials; i++) {
    aiMaterial *material = scene->mMaterials[i];
    LOGD("Processing material: {}", material->GetName().C_Str());

    Material materialAsset;

    aiString name;
    if (material->Get(AI_MATKEY_NAME, name) == AI_SUCCESS)
      materialAsset.name = name.C_Str();

    aiColor4D color;
    if (aiGetMaterialColor(material, AI_MATKEY_BASE_COLOR, &color) !=
        AI_SUCCESS) {
      aiGetMaterialColor(material, AI_MATKEY_COLOR_DIFFUSE, &color);
      materialAsset.albedo = glm::vec3(color.r, color.g, color.b);
    }

    if (aiGetMaterialColor(material, AI_MATKEY_COLOR_EMISSIVE, &color) ==
        AI_SUCCESS)
      materialAsset.emission = glm::vec4(color.r, color.g, color.b, 0);

    material->Get(AI_MATKEY_EMISSIVE_INTENSITY,
                  materialAsset.emissionIntensity);
    material->Get(AI_MATKEY_ROUGHNESS_FACTOR, materialAsset.roughness);
    material->Get(AI_MATKEY_METALLIC_FACTOR, materialAsset.metalness);

    int shadingModel = 0;
    if (material->Get(AI_MATKEY_SHADING_MODEL, shadingModel) == AI_SUCCESS) {
      bool isPhong = shadingModel == aiShadingMode_Phong ||
                     shadingModel == aiShadingMode_Blinn;
      materialAsset.shading = isPhong ? BRDF_PHONG : BRDF_PBR;
    }

    auto tryGetTexture = [&](aiTextureType type, aiString &out) {
      return material->GetTexture(type, 0, &out) == AI_SUCCESS;
    };

    aiString path;

    if (tryGetTexture(aiTextureType_BASE_COLOR, path) ||
        tryGetTexture(aiTextureType_DIFFUSE, path)) {
      materialAsset.albedoTx =
          getHandle(resolvePath(path), ImageType::IMAGE_ALBEDO);
    }

    if (tryGetTexture(aiTextureType_NORMALS, path)) {
      materialAsset.normalTx =
          getHandle(resolvePath(path), ImageType::IMAGE_NORMAL);
    }

    if (tryGetTexture(aiTextureType_EMISSIVE, path) ||
        tryGetTexture(aiTextureType_EMISSION_COLOR, path)) {
      materialAsset.normalTx =
          getHandle(resolvePath(path), ImageType::IMAGE_EMISSION);
    }

    aiString roughnessPath;
    aiString metalnessPath;
    aiString aoPath;

    bool hasRoughness =
        tryGetTexture(aiTextureType_DIFFUSE_ROUGHNESS, roughnessPath);
    bool hasMetalness = tryGetTexture(aiTextureType_METALNESS, metalnessPath);
    bool hasAO = tryGetTexture(aiTextureType_AMBIENT_OCCLUSION, metalnessPath);

    bool isARM =
        hasRoughness && (!hasMetalness || roughnessPath == metalnessPath);

    if (isARM) {
      LOGD("ARM texture detected")
      auto armHandle =
          getHandle(resolvePath(roughnessPath), ImageType::IMAGE_ARM);
      materialAsset.roughnessTx = armHandle;
      materialAsset.metalnessTx = armHandle;
      materialAsset.aoTx = armHandle;
    } else {
      if (hasRoughness)
        materialAsset.roughnessTx =
            loadImage(resolvePath(roughnessPath), ImageType::IMAGE_ROUGHNESS);

      if (hasMetalness)
        materialAsset.metalnessTx =
            loadImage(resolvePath(metalnessPath), ImageType::IMAGE_METALNESS);

      if (hasAO)
        materialAsset.aoTx =
            loadImage(resolvePath(aoPath), ImageType::IMAGE_AO);
    }

    assimpMaterials.push_back(m_materials.emplace(materialAsset));
  }

  for (unsigned int i = 0; i < scene->mNumMeshes; i++) {
    aiMesh *mesh = scene->mMeshes[i];
    VAO &vao = m_resources->get(m_vao);

    LOGD("Processing mesh: {}", mesh->mName.C_Str());

    // Vertex allocation ----------------
    auto vertexOffset = m_vertexAllocator.allocate(mesh->mNumVertices);

    if (!vertexOffset) {
      LOGE("Failed to allocate vertex range");
      return false;
    }

    const size_t vertexOffsetBytes =
        static_cast<size_t>(*vertexOffset) * sizeof(aiVector3D);

    // Index allocation ----------------
    const uint32_t numIndices = mesh->mNumFaces * 3;
    auto indicesOffset = m_indexAllocator.allocate(numIndices);

    if (!indicesOffset) {
      m_vertexAllocator.release(*vertexOffset, mesh->mNumVertices);
      LOGE("Failed to allocate index range");
      return false;
    }

    const size_t faceOffsetBytes =
        static_cast<size_t>(*indicesOffset) * sizeof(uint32_t);

    // Positions ----------------
    vao.loadVertexAttribute(0, 3, mesh->mNumVertices * sizeof(aiVector3D),
                            mesh->mVertices, VAO::AttributeType::FLOAT,
                            GL_FLOAT, 0, 0, false, vertexOffsetBytes);

    // Normals ----------------
    if (mesh->HasNormals()) {
      vao.loadVertexAttribute(1, 3, mesh->mNumVertices * sizeof(aiVector3D),
                              mesh->mNormals, VAO::AttributeType::FLOAT,
                              GL_FLOAT, 0, 0, false, vertexOffsetBytes);
    }

    // Tangents ----------------
    if (mesh->HasTangentsAndBitangents()) {
      vao.loadVertexAttribute(2, 3, mesh->mNumVertices * sizeof(aiVector3D),
                              mesh->mTangents, VAO::AttributeType::FLOAT,
                              GL_FLOAT, 0, 0, false, vertexOffsetBytes);
    }

    // Texture coordinates ----------------
    if (mesh->HasTextureCoords(0)) {
      std::vector<glm::vec2> texCoords;
      texCoords.reserve(mesh->mNumVertices);

      for (unsigned int j = 0; j < mesh->mNumVertices; j++) {
        texCoords.emplace_back(mesh->mTextureCoords[0][j].x,
                               mesh->mTextureCoords[0][j].y);
      }

      vao.loadVertexAttribute(
          3, 2, texCoords.size() * sizeof(glm::vec2), texCoords.data(),
          VAO::AttributeType::FLOAT, GL_FLOAT, 0, 0, false,
          static_cast<size_t>(*vertexOffset) * sizeof(glm::vec2));
    }

    // Element buffer ----------------
    std::vector<uint32_t> indices;
    indices.reserve(numIndices);

    for (unsigned int j = 0; j < mesh->mNumFaces; j++) {
      const aiFace &face = mesh->mFaces[j];

      indices.insert(indices.end(), face.mIndices,
                     face.mIndices + face.mNumIndices);
    }

    vao.loadElementBuffer(indices.size() * sizeof(uint32_t), indices.data(),
                          faceOffsetBytes);

    // Mesh asset ----------------
    Mesh meshAsset{.name = mesh->mName.C_Str(),
                   .path = modelPath,
                   .numVertex = mesh->mNumVertices,
                   .numIndices = numIndices,
                   .vertexOffset = *vertexOffset,
                   .indicesOffset = *indicesOffset,
                   .aabb = calculateAABB(mesh)};

    meshes.push_back(m_meshes.emplace(meshAsset));
    materials.push_back(assimpMaterials[mesh->mMaterialIndex]);
  }

  return true;
}
