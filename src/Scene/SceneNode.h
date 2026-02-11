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

  Vec3 position;
  Vec3 rotation;
  Vec3 scale;

  SceneNode *parent;
  std::vector<SceneNode *> children;

  std::string meshPath;
  std::shared_ptr<Model> model;

  float boundingRadius;

  SceneNode();
  ~SceneNode();

  void AddChild(SceneNode *child);
  Mat4 GetLocalTransform() const;
  Mat4 GetWorldTransform() const;

  Vec3 GetWorldCenter() const;
  float GetWorldRadius() const;

  void Draw(Shader &shader, const Mat4 &parentTransform = Mat4::Identity(),
            const class Frustum *frustum = nullptr);
};
