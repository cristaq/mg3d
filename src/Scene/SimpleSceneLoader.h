#pragma once

#include "Graphics/Mesh.h"
#include "Math/Vec3.h"
#include <string>
#include <vector>


// Simple scene object (no hierarchy yet)
struct SceneObject {
  std::string name;
  Vec3 position;
  Vec3 rotation; // Euler angles in degrees
  Vec3 scale;
  std::string meshPath;
  std::string texturePath;

  SceneObject() : position(0, 0, 0), rotation(0, 0, 0), scale(1, 1, 1) {}
};

// Simple scene loader (no graph structure yet)
class SimpleSceneLoader {
public:
  // Load scene from XML file
  static std::vector<SceneObject> LoadFromFile(const std::string &filepath);
};
