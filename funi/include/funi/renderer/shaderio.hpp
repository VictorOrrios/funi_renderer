#pragma once
#include <glm/glm.hpp>

// instanceBuffer
struct alignas(16) GPU_Instance {
  glm::mat4 modelWorld;
  glm::vec4 minAABB;
  glm::vec4 maxAABB;
  uint meshID;
  uint materialID;
  uint active;
};

// lightBuffer
struct alignas(16) GPU_Light {
  glm::vec4 position;  // xyz = pos, w = type
  glm::vec4 direction; // xyz = dir, w = range
  glm::vec4 color;     // rgb = color, a = intensity
  float attenuation;
  uint active;
};

struct alignas(16) GPU_MeshInfo {
  glm::vec4 minAABB;
  glm::vec4 maxAABB;
  uint numVertex;
  uint numFaces;
  uint vertexOffset = 0;
  uint facesOffset = 0;
};

struct alignas(16) DrawElementsIndirectCommand {
  uint count;         // = meshInfo[mesh].numFaces
  uint instanceCount; // = visibleCount[mesh]
  uint firstIndex;    // = meshInfo[mesh].facesOffset
  int baseVertex;     // = meshInfo[mesh].vertexOffset
  uint baseInstance;  // = compactedOffset[mesh]
};

#define MAX_SCENE_OBJECTS 2048
#define MAX_SCENE_LIGHTS 2048
#define MAX_MATERIALS 512

#define SIZE_MODEL_MAT sizeof(glm::mat4)
#define SIZE_ENABLED sizeof(bool)
#define SIZE_OBJECT sizeof(GPU_Object)
#define SIZE_AABB sizeof(GPU_AABB)
#define SIZE_LIGHT sizeof(GPU_Light)
#define SIZE_MATERIAL sizeof(GPU_Material)
