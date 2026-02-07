#pragma once

#include "SceneNode.h"
#include <string>

// Forward declarations
namespace tinyxml2 {
class XMLElement;
}

// Hierarchical scene loader (replaces SimpleSceneLoader)
class SceneLoader {
public:
  // Load scene from XML file, returns root node
  static SceneNode *LoadFromFile(const std::string &filepath);

private:
  // Recursive node parsing
  static SceneNode *ParseNode(tinyxml2::XMLElement *element);
  static void ParseChildren(tinyxml2::XMLElement *parentElement,
                            SceneNode *parentNode);
  static void LoadResources(SceneNode *node);
};
