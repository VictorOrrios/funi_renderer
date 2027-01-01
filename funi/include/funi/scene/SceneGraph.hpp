#pragma once

#include "funi/renderer/ResourceManager.hpp"
#include <funi/assets/AssetManager.hpp>
#include <funi/core/AABB.hpp>
#include <funi/core/Handle.hpp>
#include <funi/opengl/Buffer.hpp>
#include <funi/renderer/shaderio.hpp>

#include <glm/fwd.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_access.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/matrix.hpp>

#include <cstdint>
#include <set>
#include <string>

struct Node;
using NodeID = Handle<Node>;

enum class NODE_TYPE : uint8_t {
  EMPTY = 0,
  OBJECT,
  LIGHT,
};

enum class LIGHT_TYPE : uint8_t {
  POINT = 0,
  DIRECTIONAL,
  SPOT,
};

struct Transform {
  glm::vec3 position{0.0f};
  glm::quat rotation{1.0f, 0.0f, 0.0f, 0.0f};
  float scale = 1.0f;

  glm::mat4 modelLocal{1.0f};
  glm::mat4 modelWorld{1.0f};
};

struct MeshComponent {
  NodeID owner;
  Handle<Mesh> mesh;
  Handle<Material> material;
  AABB aabb;
};

struct LightComponent {
  NodeID owner;
  LIGHT_TYPE type = LIGHT_TYPE::POINT;
  glm::vec3 color = {1, 1, 1};
  float instensity = 1.0;
  float attenuation = 1.0;
  float range = 1.0;
};

struct ComponentHandle {
  union {
    Handle<MeshComponent> mesh;
    Handle<LightComponent> light;
  };

  ComponentHandle() : mesh{} {}
};

struct Node {
  NODE_TYPE type;
  std::string name;
  Transform transform;
  ComponentHandle data;
  NodeID parent;
  NodeID nextSibling;
  NodeID prevSibling;
  NodeID firstChild;
  bool enabled = true;
};

class SceneGraph {
public:
  SceneGraph(AssetManager *aManager, ResourceManager *rManager);
  ~SceneGraph();

  void destroy();

  NodeID addChild(const NodeID parent, NODE_TYPE type);
  void removeNode(const NodeID node);
  void moveNode(const NodeID node, const NodeID newParent,
                const NodeID prevSibling);

  void updateNodeTransform(const NodeID node);
  void updateNodeData(const NodeID node);

  bool updateBuffers();

  Node &get(const NodeID node);
  const Node &get(const NodeID node) const;

  MeshComponent &getMeshComponent(const ComponentHandle data);
  const MeshComponent &getMeshComponent(const ComponentHandle data) const;

  LightComponent &getLightComponent(const ComponentHandle data);
  const LightComponent &getLightComponent(const ComponentHandle data) const;

  bool valid(const NodeID node) const;

private:
  void updateWorldMat(NodeID node);
  bool extractTRS(const glm::mat4 &matrix, glm::vec3 &position,
                  glm::quat &rotation, float &scale) const;
  void moveLocalTransform(NodeID node);
  void updateLocalMat(NodeID node);
  bool isDescendant(NodeID node, NodeID potentialAncestor) const;
  void setDirty(NodeID node);

  GPU_Instance MeshComponentIdxToGPU(uint32_t idx) const;
  GPU_Light LightComponentIdxToGPU(uint32_t idx) const;

private:
  SlotMap<Node> m_scene;
  SlotMap<MeshComponent> m_meshComponent;
  SlotMap<LightComponent> m_lightComponent;
  NodeID m_root;

  Handle<Buffer> m_instances;
  Handle<Buffer> m_lights;

  std::set<uint32_t> m_dirtyMeshComp;
  std::set<uint32_t> m_dirtyLightComp;

  AssetManager *m_assetManager;
  ResourceManager *m_resourceManager;
};
