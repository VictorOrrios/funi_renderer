#include <funi/assets/AssetManager.hpp>
#include <funi/core/Handle.hpp>
#include <funi/opengl/VAO.hpp>

#include <cmath>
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

Material loadMaterial(aiMaterial *src) {
  Material dst;

  // Name
  aiString name;
  if (src->Get(AI_MATKEY_NAME, name) == AI_SUCCESS) {
    dst.name = name.C_Str();
  }

  // Albedo
  aiColor4D color;
  if (aiGetMaterialColor(src, AI_MATKEY_BASE_COLOR, &color) != AI_SUCCESS) {
    aiGetMaterialColor(src, AI_MATKEY_COLOR_DIFFUSE, &color);
    dst.albedo = glm::vec3(color.r, color.g, color.b);
  }

  // Emission
  if (aiGetMaterialColor(src, AI_MATKEY_COLOR_EMISSIVE, &color) == AI_SUCCESS) {
    dst.emission = glm::vec4(color.r, color.g, color.b, 0);
  }

  // Emission intensity
  src->Get(AI_MATKEY_EMISSIVE_INTENSITY, dst.emissionIntensity);

  // Roughness
  src->Get(AI_MATKEY_ROUGHNESS_FACTOR, dst.roughness);

  // Metalness
  src->Get(AI_MATKEY_METALLIC_FACTOR, dst.metalness);

  // Shading model
  int shadingModel = 0;
  if (src->Get(AI_MATKEY_SHADING_MODEL, shadingModel) == AI_SUCCESS) {
    switch (shadingModel) {
    case aiShadingMode_Phong:
    case aiShadingMode_Blinn:
      dst.shading = BRDF_PHONG;
      break;

    case aiShadingMode_PBR_BRDF:
    case aiShadingMode_CookTorrance:
    default:
      dst.shading = BRDF_PBR;
      break;
    }
  }

  return dst;
}

void printMaterial(const Material &materialAsset) {
  LOGD("Albedo: {}, {}, {}", materialAsset.albedo.r, materialAsset.albedo.g,
       materialAsset.albedo.b);

  LOGD("Emission: {}, {}, {}", materialAsset.emission.r,
       materialAsset.emission.g, materialAsset.emission.b);

  LOGD("Roughness: {}", materialAsset.roughness);
  LOGD("Metalness: {}", materialAsset.metalness);
  LOGD("Emission intensity: {}", materialAsset.emissionIntensity);
  LOGD("Shading: {}", static_cast<int>(materialAsset.shading));
}

bool AssetManager::loadMesh(std::string path, std::vector<Handle<Mesh>> &meshes,
                            std::vector<Handle<Material>> &materials) {
  Assimp::Importer importer;

  const aiScene *scene =
      importer.ReadFile(path, aiProcessPreset_TargetRealtime_Quality);

  if (!scene || !scene->mRootNode ||
      (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE)) {
    LOGE(importer.GetErrorString())
    return false;
  }

  LOGI("{} loaded", path)

  std::vector<Handle<Material>> assimpMaterials;

  for (unsigned int i = 0; i < scene->mNumMaterials; i++) {
    aiMaterial *material = scene->mMaterials[i];

    LOGD("Processing material: {}", material->GetName().C_Str());

    Material materialAsset = loadMaterial(material);

    auto rHandle = m_materials.emplace(materialAsset);
    assimpMaterials.push_back(rHandle);
  }

  for (unsigned int i = 0; i < scene->mNumMeshes; i++) {
    aiMesh *mesh = scene->mMeshes[i];
    LOGD("Processing mesh: {}", mesh->mName.C_Str())

    glm::vec3 minPos(INFINITY);
    glm::vec3 maxPos(-INFINITY);

    LOGD("Create VAO")
    auto rVAO = m_resources->createVAO();
    LOGD("Get VAO")
    VAO &vao = m_resources->get(rVAO);
    LOGD("Bind VAO")
    vao.bind();

    // Vertex
    LOGD("Processing inPos")
    vao.loadVertexAttribute(
        0, 3, mesh->mNumVertices * sizeof(mesh->mVertices[0]), mesh->mVertices);

    if (mesh->HasNormals()) {
      LOGD("Processing inNormal")
      vao.loadVertexAttribute(1, 3, mesh->mNumVertices * sizeof(aiVector3D),
                              mesh->mNormals);
    }

    if (mesh->HasTangentsAndBitangents()) {
      LOGD("Processing inTangent")
      vao.loadVertexAttribute(2, 3, mesh->mNumVertices * sizeof(aiVector3D),
                              mesh->mTangents);
    }

    if (mesh->HasTextureCoords(0)) {
      LOGD("Processing inTexCoor")
      std::vector<glm::vec2> texCoords;
      texCoords.reserve(mesh->mNumVertices);

      for (unsigned int j = 0; j < mesh->mNumVertices; j++) {
        texCoords.emplace_back(mesh->mTextureCoords[0][j].x,
                               mesh->mTextureCoords[0][j].y);
      }

      vao.loadVertexAttribute(3, 2, texCoords.size() * sizeof(glm::vec2),
                              texCoords.data());
    }

    // Faces
    LOGD("Processing faces")
    vao.loadElementBuffer(mesh->mNumFaces * sizeof(mesh->mFaces[0]),
                          mesh->mFaces);

    Mesh meshAsset = {.name = mesh->mName.C_Str(),
                      .path = path,
                      .vao = rVAO,
                      .numVertex = mesh->mNumVertices,
                      .numFaces = mesh->mNumFaces,
                      .aabb = calculateAABB(mesh)};
    auto rHandle = m_meshes.emplace(meshAsset);
    meshes.push_back(rHandle);
    materials.push_back(assimpMaterials[mesh->mMaterialIndex]);
  }

  return true;
}
