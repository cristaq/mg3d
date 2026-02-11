#pragma once

#include "Graphics/Mesh.h"
#include "Math/Vec3.h"
#include <string>
#include <vector>

struct SceneObject {
  std::string name;
  Vec3 position;
  Vec3 rotation;
  Vec3 scale;
  std::string meshPath;
  std::string texturePath;

  SceneObject() : position(0, 0, 0), rotation(0, 0, 0), scale(1, 1, 1) {}
};

class SimpleSceneLoader {
public:
  static std::vector<SceneObject> LoadFromFile(const std::string &filepath);
};
