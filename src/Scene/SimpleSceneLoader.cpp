#include "SimpleSceneLoader.h"
#include <iostream>
#include <tinyxml2.h>

using namespace tinyxml2;

std::vector<SceneObject>
SimpleSceneLoader::LoadFromFile(const std::string &filepath) {
  std::vector<SceneObject> objects;

  XMLDocument doc;
  XMLError result = doc.LoadFile(filepath.c_str());

  if (result != XML_SUCCESS) {
    std::cerr << "Failed to load scene file: " << filepath << std::endl;
    std::cerr << "Error: " << doc.ErrorStr() << std::endl;
    return objects;
  }

  std::cout << "Loading scene from: " << filepath << std::endl;

  // Get root <scene> element
  XMLElement *sceneElement = doc.FirstChildElement("scene");
  if (!sceneElement) {
    std::cerr << "No <scene> root element found!" << std::endl;
    return objects;
  }

  // Parse each <object> element
  for (XMLElement *objectElement = sceneElement->FirstChildElement("object");
       objectElement != nullptr;
       objectElement = objectElement->NextSiblingElement("object")) {

    SceneObject obj;

    // Get object name
    const char *name = objectElement->Attribute("name");
    if (name) {
      obj.name = name;
    }

    // Parse transform
    XMLElement *transformElement =
        objectElement->FirstChildElement("transform");
    if (transformElement) {
      // Position
      XMLElement *posElement = transformElement->FirstChildElement("position");
      if (posElement) {
        posElement->QueryFloatAttribute("x", &obj.position.x);
        posElement->QueryFloatAttribute("y", &obj.position.y);
        posElement->QueryFloatAttribute("z", &obj.position.z);
      }

      // Rotation
      XMLElement *rotElement = transformElement->FirstChildElement("rotation");
      if (rotElement) {
        rotElement->QueryFloatAttribute("x", &obj.rotation.x);
        rotElement->QueryFloatAttribute("y", &obj.rotation.y);
        rotElement->QueryFloatAttribute("z", &obj.rotation.z);
      }

      // Scale
      XMLElement *scaleElement = transformElement->FirstChildElement("scale");
      if (scaleElement) {
        scaleElement->QueryFloatAttribute("x", &obj.scale.x);
        scaleElement->QueryFloatAttribute("y", &obj.scale.y);
        scaleElement->QueryFloatAttribute("z", &obj.scale.z);
      }
    }

    // Parse mesh path
    XMLElement *meshElement = objectElement->FirstChildElement("mesh");
    if (meshElement) {
      const char *meshPath = meshElement->Attribute("path");
      if (meshPath) {
        obj.meshPath = meshPath;
      }
    }

    // Parse texture path
    XMLElement *textureElement = objectElement->FirstChildElement("texture");
    if (textureElement) {
      const char *texturePath = textureElement->Attribute("path");
      if (texturePath) {
        obj.texturePath = texturePath;
      }
    }

    objects.push_back(obj);
    std::cout << "  Loaded object: " << obj.name << std::endl;
    std::cout << "    Position: (" << obj.position.x << ", " << obj.position.y
              << ", " << obj.position.z << ")" << std::endl;
    std::cout << "    Mesh: " << obj.meshPath << std::endl;
  }

  std::cout << "Loaded " << objects.size() << " objects from scene."
            << std::endl;

  return objects;
}
