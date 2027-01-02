#pragma once
#include <glm/glm.hpp>

// instanceBuffer
struct alignas(16) GPU_Instance {
  glm::mat4 modelWorld;
  glm::vec4 minAABB;
  glm::vec4 maxAABB;
  uint meshID;
  uint meshGen;
  uint materialID;
  uint materialGen;
  uint active = 0;
};

// lightBuffer
struct alignas(16) GPU_Light {
  glm::vec4 position;  // xyz = pos
  glm::vec4 direction; // xyz = dir
  glm::vec4 color;     // rgb = color, a = intensity
  uint active = 0;
  uint type;
  float range;
  float attenuation;
};

struct alignas(16) GPU_MeshInfo {
  glm::vec4 minAABB = {0, 0, 0, 0};
  glm::vec4 maxAABB = {0, 0, 0, 0};
  uint numVertex = 0;
  uint numIndices = 0;
  uint vertexOffset = 0;
  uint indicesOffset = 0;
  uint generation = std::numeric_limits<std::uint32_t>::max();
};

struct alignas(16) GPU_Material {
  glm::vec4 albedo = {1, 0, 1, 0};   // rgb = color
  glm::vec4 emission = {1, 1, 1, 0}; // rgb = color, a = intensity
  uint64_t albedoTx;
  uint64_t normalTx;
  uint64_t aoTx;
  uint64_t roughnessTx;
  uint64_t metalnessTx;
  uint64_t emissionTx;
  float roughness = 1.0f;
  float metalness = 0.0f;
  uint shading = 0;
  uint generation = std::numeric_limits<std::uint32_t>::max();
};

struct alignas(16) GPU_DrawElementsIndirectCommand {
  uint count = 0;         // = meshInfo[mesh].numIndices
  uint instanceCount = 0; // = visibleCount[mesh]
  uint firstIndex = 0;    // = meshInfo[mesh].indicesOffset
  int baseVertex = 0;     // = meshInfo[mesh].vertexOffset
  uint baseInstance = 0;  // = compactedOffset[mesh]
};

struct GPU_Counter {
  uint visibleCount = 0;
  uint writeIndex = 0;
};

struct GPU_Camera {};

#define MAX_SCENE_OBJECTS 2048
#define MAX_SCENE_LIGHTS 2048
#define MAX_ASSET_MATERIALS 512
#define MAX_ASSETS_MESH 64
