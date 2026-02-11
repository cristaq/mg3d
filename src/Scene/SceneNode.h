#pragma once

#include "Graphics/Mesh.h"
#include "Graphics/Model.h"
#include "Graphics/Shader.h"
#include "Graphics/Texture.h"
#include "Math/Mat4.h"
#include "Math/Vec3.h"
#include <memory>
#include <string>
#include <vector>

class SceneNode {
public:
  std::string name;

  // Local transform (relative to parent)
  Vec3 position;
  Vec3 rotation; // Euler angles in degrees
  Vec3 scale;

  // Hierarchy
  SceneNode *parent;
  std::vector<SceneNode *> children;

  // Rendering resources
  std::string meshPath;
  std::string diffuseTexturePath;
  std::shared_ptr<Mesh> mesh;
  std::shared_ptr<Model> model;
  std::shared_ptr<Material> material;

  // Bounding volume for culling
  float boundingRadius;

  // Constructor
  SceneNode();
  ~SceneNode();

  // Hierarchy management
  void AddChild(SceneNode *child);

  // Transform calculation
  Mat4 GetLocalTransform() const;
  Mat4 GetWorldTransform() const;

  // Bounding volume helpers
  Vec3 GetWorldCenter() const;
  float GetWorldRadius() const;

  // Recursive drawing with optional frustum culling
  void Draw(Shader &shader, const Mat4 &parentTransform = Mat4::Identity(),
            const class Frustum *frustum = nullptr);
};
