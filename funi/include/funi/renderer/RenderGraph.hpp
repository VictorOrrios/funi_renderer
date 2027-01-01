#pragma once

#include <funi/core/Handle.hpp>
#include <funi/opengl/Buffer.hpp>
#include <funi/opengl/FBO.hpp>
#include <funi/opengl/Texture.hpp>
#include <funi/renderer/ResourceManager.hpp>
#include <funi/scene/SceneGraph.hpp>

struct Camera;

class RenderGraph {
public:
  RenderGraph(SceneGraph *scene, ResourceManager *rManager)
      : m_scene(scene), m_resources(rManager) {}
  ~RenderGraph() { destroy(); }

  void destroy() {}

  void renderFrame(float time, uint frameInFlight,
                   Handle<Texture> renderTarget) {}

  bool resizeResources(uint width, uint height) { return true; }

private:
  SceneGraph *m_scene;
  ResourceManager *m_resources;

  // Frustrum culling -----------------------
  // --- INPUT
  // Scene object UBO        // GPU_Instance[MAX_SCENE_OBJECTS]
  // Scene mesh info UBO     // GPU_MeshInfo[MAX_SCENE_OBJECTS]
  Buffer m_frustrumUBO;      // vec4 planes[6];
  Buffer m_visibilitySSBO;   // uint[MAX_SCENE_OBJECTS]
  Buffer m_counterSSBO;      // GPU_Counter[MAX_ASSETS_MESH]
  Buffer m_drawCommandsSSBO; // GPU_DrawElementsIndirectCommand[MAX_ASSETS_MESH]
  // --- OUTPUT
  Buffer m_instModelSSBO;    // glm::mat4[MAX_SCENE_OBJECTS]
  Buffer m_instMaterialSSBO; // uint32_t[MAX_SCENE_OBJECTS]

  // Geometry pass -----------------------
  // --- INPUT
  // Scene material UBO // GPU_Material[MAX_ASSET_MATERIALS]
  // Bindless textures  // uint64_t pointer
  Buffer m_camera; // GPU_Camera
  // --- OUTPUT
  FBO m_geometryFBO;
  // 0: Albedo, GL_SRGB8_ALPHA8
  // 1: Normal, GL_RG16_SNORM (Octahedral encoding)
  // 2: ARMB, GL_RGBA8
  // 3: Emission, GL_RGBA16F
  // D: Depth, GL_DEPTH_COMPONENT32F

  // AO pass -----------------------
  // Depth buffer (Input)
  // ARMB buffer (Input/Output)

  // Shading pass -----------------------
  // --- INPUT
  // m_geometryFBO
  // Scene light UBO // GPU_Light[MAX_SCENE_LIGHTS]
  // --- OUTPUT
  Texture shaded; // GL_RGBA16F

  // Tonemapping pass -----------------------
  // shaded (Input)
  // renderTarget (Output), GL_SRGB8_ALPHA8
};
