#include <funi/renderer/shaderio.hpp>
#include <funi/scene/SceneGraph.hpp>

SceneGraph::SceneGraph(AssetManager *aManager)
    : m_assetManager(aManager),
      m_modelMat(GL_UNIFORM_BUFFER, GL_DYNAMIC_DRAW, GL_MAP_WRITE_BIT),
      m_aabbs(GL_UNIFORM_BUFFER, GL_DYNAMIC_DRAW, GL_MAP_WRITE_BIT),
      m_objectInfo(GL_UNIFORM_BUFFER, GL_DYNAMIC_DRAW, GL_MAP_WRITE_BIT),
      m_lightInfo(GL_UNIFORM_BUFFER, GL_DYNAMIC_DRAW, GL_MAP_WRITE_BIT) {

  Node root = {
      .type = NODE_TYPE::EMPTY, .name = "Scene root", .enabled = false};
  m_root = m_scene.emplace(root);

  m_modelMat.allocate(SIZE_MODEL_MAT * (MAX_SCENE_OBJECTS + MAX_SCENE_LIGHTS));
  m_aabbs.allocate(SIZE_AABB * MAX_SCENE_OBJECTS);
  m_objectInfo.allocate(SIZE_OBJECT * MAX_SCENE_OBJECTS);
  m_lightInfo.allocate(SIZE_LIGHT * MAX_SCENE_LIGHTS);
}

SceneGraph::~SceneGraph() { destroy(); }

void SceneGraph::destroy() {
  m_scene.clear();
  m_meshComponent.clear();
  m_lightComponent.clear();
  m_root = {};

  m_dirtyNodes.clear();
  m_dirty = true;

  m_modelMat.destroy();
  m_aabbs.destroy();
  m_objectInfo.destroy();
  m_lightInfo.destroy();

  m_assetManager = nullptr;
}

NodeID SceneGraph::addChild(const NodeID parent, NODE_TYPE type) {
  Node &pNode = m_scene.get(parent);

  std::string name;
  switch (type) {
  case NODE_TYPE::EMPTY:
    name = "Empty node";
    break;
  case NODE_TYPE::LIGHT:
    name = "Point light";
    break;
  case NODE_TYPE::OBJECT:
    name = "Empty object";
    break;
  }

  Node node = {.type = type,
               .name = name,
               .parent = parent,
               .nextSibling = pNode.firstChild};

  auto ref = m_scene.emplace(node);

  pNode.firstChild = ref;

  if (valid(node.nextSibling))
    get(node.nextSibling).prevSibling = ref;

  updateWorldMat(ref);

  setDirty(ref);

  return ref;
}

void SceneGraph::removeNode(const NodeID node) {
  auto &n = get(node);

  auto &p = get(n.parent);
  if (p.firstChild == node)
    p.firstChild = n.nextSibling;

  if (valid(n.prevSibling))
    get(n.prevSibling).nextSibling = n.nextSibling;
  if (valid(n.nextSibling))
    get(n.nextSibling).prevSibling = n.prevSibling;

  setDirty(node);

  while (valid(n.firstChild))
    removeNode(n.firstChild);

  switch (n.type) {
  case NODE_TYPE::EMPTY:
    break;
  case NODE_TYPE::LIGHT:
    m_lightComponent.destroy(n.data.light);
    break;
  case NODE_TYPE::OBJECT:
    m_meshComponent.destroy(n.data.mesh);
    break;
  }
  m_scene.destroy(node);
}

void SceneGraph::moveNode(const NodeID node, const NodeID newParent,
                          const NodeID prevSibling) {
  if (node == m_root || node == newParent || !valid(node) ||
      !valid(newParent) || isDescendant(newParent, node))
    return;

  if (valid(prevSibling)) {
    if (get(prevSibling).parent != newParent)
      return;

    if (prevSibling == node)
      return;
  }

  auto &n = get(node);

  // Update before hierarchy
  auto &p = get(n.parent);
  if (p.firstChild == node)
    p.firstChild = n.nextSibling;

  if (valid(n.prevSibling))
    get(n.prevSibling).nextSibling = n.nextSibling;
  if (valid(n.nextSibling))
    get(n.nextSibling).prevSibling = n.prevSibling;

  // Update after hierarchy
  n.parent = newParent;
  n.prevSibling = prevSibling;

  if (!valid(prevSibling)) {
    auto &np = get(newParent);

    n.nextSibling = np.firstChild;
    np.firstChild = node;

    if (valid(n.nextSibling))
      get(n.nextSibling).prevSibling = node;
  } else {
    auto &nprev = get(prevSibling);

    n.nextSibling = nprev.nextSibling;
    nprev.nextSibling = node;

    if (valid(n.nextSibling))
      get(n.nextSibling).prevSibling = node;
  }

  moveLocalTransform(node);

  setDirty(node);
}

void SceneGraph::updateNodeTransform(const NodeID node) {
  updateLocalMat(node);
  updateWorldMat(node);
}

void SceneGraph::updateNodeData(const NodeID node) { setDirty(node); }

Node &SceneGraph::get(const NodeID node) { return m_scene.get(node); }

const Node &SceneGraph::get(const NodeID node) const {
  return m_scene.get(node);
}

MeshComponent &SceneGraph::getMeshComponent(const ComponentHandle data) {
  return m_meshComponent.get(data.mesh);
}

const MeshComponent &
SceneGraph::getMeshComponent(const ComponentHandle data) const {
  return m_meshComponent.get(data.mesh);
}

LightComponent &SceneGraph::getLightComponent(const ComponentHandle data) {
  return m_lightComponent.get(data.light);
}

const LightComponent &
SceneGraph::getLightComponent(const ComponentHandle data) const {
  return m_lightComponent.get(data.light);
}

bool SceneGraph::valid(const NodeID node) const { return m_scene.valid(node); }

void SceneGraph::updateWorldMat(NodeID node) {
  auto &n = get(node);
  auto &p = get(n.parent);

  n.transform.modelWorld = p.transform.modelWorld * n.transform.modelLocal;

  setDirty(node);

  for (NodeID child = n.firstChild; valid(child);
       child = get(child).nextSibling) {
    updateWorldMat(child);
  }
}

bool SceneGraph::extractTRS(const glm::mat4 &matrix, glm::vec3 &position,
                            glm::quat &rotation, float &scale) {
  position = glm::vec3(matrix[3]);

  const glm::mat3 linear(matrix);

  scale = glm::length(linear[0]);

  if (scale < 1e-6f)
    return false;

  const glm::mat3 rotMat = linear / scale;
  rotation = glm::normalize(glm::quat_cast(rotMat));

  return true;
}

void SceneGraph::moveLocalTransform(NodeID node) {
  auto &n = get(node);
  auto &p = get(n.parent);

  n.transform.modelLocal =
      glm::inverse(p.transform.modelWorld) * n.transform.modelWorld;

  if (!extractTRS(n.transform.modelLocal, n.transform.position,
                  n.transform.rotation, n.transform.scale))
    LOGE("Extract TRS components failed")

  setDirty(node);
}

void SceneGraph::updateLocalMat(NodeID node) {
  auto &n = m_scene.get(node);
  auto &t = n.transform;

  glm::mat4 m = glm::mat4_cast(t.rotation);
  m[0] *= t.scale;
  m[1] *= t.scale;
  m[2] *= t.scale;
  m[3] = glm::vec4(t.position, 1.0f);

  t.modelLocal = m;
}

bool SceneGraph::isDescendant(NodeID node, NodeID potentialAncestor) const {
  while (valid(node)) {
    if (node == potentialAncestor)
      return true;

    node = get(node).parent;
  }

  return false;
}

void SceneGraph::setDirty(NodeID node) {
  m_dirtyNodes.insert(node.index);
  const auto &n = get(node);
  m_dirty = true;
}
