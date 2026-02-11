#pragma once

#include "SceneNode.h"
#include <string>

// Forward declarations
namespace tinyxml2 {
class XMLElement;
}

class SceneLoader {
public:
  static SceneNode *LoadFromFile(const std::string &filepath);

private:
  static SceneNode *ParseNode(tinyxml2::XMLElement *element);
  static void ParseChildren(tinyxml2::XMLElement *parentElement,
                            SceneNode *parentNode);
  static void LoadResources(SceneNode *node);
};
