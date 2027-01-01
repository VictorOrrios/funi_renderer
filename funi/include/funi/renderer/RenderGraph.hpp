#pragma once

#include <funi/core/Handle.hpp>
#include <funi/opengl/Texture.hpp>
#include <funi/renderer/ResourceManager.hpp>
#include <funi/scene/SceneGraph.hpp>

class RenderGraph {
public:
  RenderGraph(SceneGraph *scene, ResourceManager *rManager)
      : m_scene(scene), m_resources(rManager) {}
  ~RenderGraph() { destroy(); }

  void destroy() {}

  void renderFrame(float time, uint frameInFlight,
                   Handle<Texture> renderTarget) {

                   }

private:
  SceneGraph *m_scene;
  ResourceManager *m_resources;
};
