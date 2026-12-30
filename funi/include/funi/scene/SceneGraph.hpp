#pragma once

#include "funi/core/Handle.hpp"
#include <cstdint>
#include <funi/assets/AssetManager.hpp>
#include <funi/core/AABB.hpp>

#include <glm/fwd.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <string>
#include <vector>

enum NODE_TYPE : uint8_t {
  NODE_EMPTY = 0,
  NODE_OBJECT,
  NODE_LIGHT,
};

enum LIGHT_TYPE : uint8_t {
  LIGHT_POINT = 0,
  LIGHT_DIRECTIONAL,
  LIGHT_SPOT,
};

struct Transform {
  glm::vec3 position{0.0f};
  glm::quat rotation{1.0f, 0.0f, 0.0f, 0.0f};
  glm::vec3 scale{1.0f};

  glm::mat4 modelLocal{1.0f};
  glm::mat4 modelWorld{1.0f};

  bool dirty = true;
};

struct ComponentHandle {
  uint32_t index;
  uint32_t generation;
};

struct MeshComponent {
  Handle<Mesh> mesh;
  Handle<Material> material;
  AABB aabb;
};

struct LightComponent {
  LIGHT_TYPE type = LIGHT_TYPE::LIGHT_POINT;
  glm::vec3 color = {1, 1, 1};
  float power = 1.0;
  float attenuation = 1.0;
};

struct Node;
using NodeID = Handle<Node>;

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
  SceneGraph(AssetManager *aManager) : m_assetManager(aManager) {
    Node root = {
        .type = NODE_TYPE::NODE_EMPTY, .name = "Scene root", .enabled = false};
    m_root = m_scene.emplace(root);
  }

  ~SceneGraph() { destroy(); }

  void destroy() {}

  NodeID addChild(NodeID parent, NODE_TYPE type) {
    Node &pNode = m_scene.get(parent);

    std::string name;
    switch (type) {
    case NODE_EMPTY:
      name = "Empty node";
      break;
    case NODE_LIGHT:
      name = "Point light";
      break;
    case NODE_OBJECT:
      name = "Empty object";
      break;
    }

    Node node = {.type = type, .name = name, .nextSibling = pNode.firstChild};

    auto ref = m_scene.emplace(node);
    pNode.firstChild = ref;
    updateWorldTransform(ref);

    m_dirtyIndices.push_back(ref.index);
    m_dirty = true;

    return ref;
  }

  void removeNode(NodeID node) {
    auto &n = get(node);

    auto &p = get(n.parent);
    if (p.firstChild == node)
      p.firstChild = n.nextSibling;

    if (valid(n.prevSibling))
      get(n.prevSibling).nextSibling = n.nextSibling;
    if (valid(n.nextSibling))
      get(n.nextSibling).nextSibling = n.nextSibling;

    m_dirtyIndices.push_back(node.index);
    m_dirty = true;

    if (valid(n.firstChild))
      removeNode(n.firstChild);
  }

  void moveNode(NodeID node, NodeID newParent, NodeID prevSibling) {
    auto &n = get(node);

    // Update before heriarchy
    auto &p = get(n.parent);
    if (p.firstChild == node)
      p.firstChild = n.nextSibling;

    if (valid(n.prevSibling))
      get(n.prevSibling).nextSibling = n.nextSibling;
    if (valid(n.nextSibling))
      get(n.nextSibling).nextSibling = n.nextSibling;

    // Update after heriarchy
    n.parent = newParent;
    n.prevSibling = prevSibling;

    if (!valid(prevSibling)) {
      auto &np = get(newParent);
      n.nextSibling = np.firstChild;
      np.firstChild = node;
    } else {
      auto &nprev = get(prevSibling);
      n.nextSibling = nprev.nextSibling;
      if (valid(n.nextSibling))
        get(n.nextSibling).prevSibling = node;
    }

    updateWorldTransform(node);

    m_dirtyIndices.push_back(node.index);
    m_dirty = true;
  }

  Node &get(NodeID node) { return m_scene.get(node); }
  const Node &get(NodeID node) const { return m_scene.get(node); }
  bool valid(NodeID node) const { return m_scene.valid(node); }

private:
  void updateWorldTransform(NodeID node, bool updateSibling = false) {
    auto &n = get(node);
    auto &p = get(n.parent);

    n.transform.modelWorld = n.transform.modelLocal * p.transform.modelWorld;

    if (updateSibling && valid(n.nextSibling))
      updateWorldTransform(n.nextSibling, updateSibling);
    if (valid(n.firstChild))
      updateWorldTransform(n.firstChild, updateSibling);
  }

private:
  AssetManager *m_assetManager;
  SlotMap<Node> m_scene;
  SlotMap<MeshComponent> m_meshComponent;
  SlotMap<LightComponent> m_lightComponent;
  NodeID m_root;
  NodeID m_selected;
  std::vector<uint32_t> m_dirtyIndices;
  bool m_dirty = true;
};
