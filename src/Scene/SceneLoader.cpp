#include "SceneLoader.h"
#include <iostream>
#include <tinyxml2.h>

using namespace tinyxml2;

SceneNode *SceneLoader::LoadFromFile(const std::string &filepath) {
  XMLDocument doc;
  XMLError result = doc.LoadFile(filepath.c_str());

  if (result != XML_SUCCESS) {
    std::cerr << "Failed to load scene file: " << filepath << std::endl;
    return nullptr;
  }

  std::cout << "\n=== Loading Hierarchical Scene ===" << std::endl;
  std::cout << "From: " << filepath << std::endl;

  XMLElement *sceneElement = doc.FirstChildElement("scene");
  if (!sceneElement) {
    std::cerr << "No <scene> root element!" << std::endl;
    return nullptr;
  }

  // Parse first object as root (can have multiple roots if needed)
  XMLElement *objectElement = sceneElement->FirstChildElement("object");
  if (!objectElement) {
    std::cerr << "No  <object> elements!" << std::endl;
    return nullptr;
  }

  SceneNode *root = ParseNode(objectElement);
  std::cout << "=== Scene Loaded! ===" << std::endl << std::endl;

  return root;
}

SceneNode *SceneLoader::ParseNode(XMLElement *element) {
  SceneNode *node = new SceneNode();

  // Parse name
  const char *name = element->Attribute("name");
  if (name) {
    node->name = name;
    std::cout << "  Loading: " << name << std::endl;
  }

  // Parse transform
  XMLElement *transformElement = element->FirstChildElement("transform");
  if (transformElement) {
    XMLElement *posElement = transformElement->FirstChildElement("position");
    if (posElement) {
      posElement->QueryFloatAttribute("x", &node->position.x);
      posElement->QueryFloatAttribute("y", &node->position.y);
      posElement->QueryFloatAttribute("z", &node->position.z);
    }

    XMLElement *rotElement = transformElement->FirstChildElement("rotation");
    if (rotElement) {
      rotElement->QueryFloatAttribute("x", &node->rotation.x);
      rotElement->QueryFloatAttribute("y", &node->rotation.y);
      rotElement->QueryFloatAttribute("z", &node->rotation.z);
    }

    XMLElement *scaleElement = transformElement->FirstChildElement("scale");
    if (scaleElement) {
      scaleElement->QueryFloatAttribute("x", &node->scale.x);
      scaleElement->QueryFloatAttribute("y", &node->scale.y);
      scaleElement->QueryFloatAttribute("z", &node->scale.z);
    }
  }

  // Parse mesh path
  XMLElement *meshElement = element->FirstChildElement("mesh");
  if (meshElement) {
    const char *meshPath = meshElement->Attribute("path");
    if (meshPath) {
      node->meshPath = meshPath;
    }
  }

  // Load actual resources
  if (!node->meshPath.empty()) {
    node->model = std::make_shared<Model>(node->meshPath);
    // Use the actual bounding radius from the model
    node->boundingRadius = node->model->GetBoundingRadius();
  } else {
    // No mesh - use small default radius
    node->boundingRadius = 0.5f;
  }

  // Parse children (RECURSIVE!)
  XMLElement *childrenElement = element->FirstChildElement("children");
  if (childrenElement) {
    for (XMLElement *childObj = childrenElement->FirstChildElement("object");
         childObj; childObj = childObj->NextSiblingElement("object")) {

      SceneNode *child = ParseNode(childObj); // RECURSION!
      node->AddChild(child);
    }
  }

  return node;
}
