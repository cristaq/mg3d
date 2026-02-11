#include "SceneLoader.h"
#include "Graphics/MeshExporter.h"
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

  // Parse material
  XMLElement *materialElement = element->FirstChildElement("material");
  if (materialElement) {
    node->material = std::make_shared<Material>();

    // Diffuse Texture
    const char *texturePath = materialElement->Attribute("diffuseTexture");
    if (texturePath) {
      node->diffuseTexturePath = texturePath;
    }

    // Diffuse Color
    XMLElement *diffuseElement = materialElement->FirstChildElement("diffuse");
    if (diffuseElement) {
      diffuseElement->QueryFloatAttribute("r", &node->material->diffuseColor.x);
      diffuseElement->QueryFloatAttribute("g", &node->material->diffuseColor.y);
      diffuseElement->QueryFloatAttribute("b", &node->material->diffuseColor.z);
    }

    // Specular Color
    XMLElement *specularElement =
        materialElement->FirstChildElement("specular");
    if (specularElement) {
      specularElement->QueryFloatAttribute("r",
                                           &node->material->specularColor.x);
      specularElement->QueryFloatAttribute("g",
                                           &node->material->specularColor.y);
      specularElement->QueryFloatAttribute("b",
                                           &node->material->specularColor.z);
    }

    // Shininess
    float shininess;
    if (materialElement->QueryFloatAttribute("shininess", &shininess) ==
        XML_SUCCESS) {
      node->material->shininess = shininess;
    }
  }

  // Load actual resources
  LoadResources(node);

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

void SceneLoader::LoadResources(SceneNode *node) {
  // Load texture if path exists
  if (!node->diffuseTexturePath.empty()) {
    // If material doesn't exist yet, create default
    if (!node->material) {
      node->material = std::make_shared<Material>();
    }
    node->material->diffuseTexture =
        std::make_shared<Texture>(node->diffuseTexturePath);
  }

  // Load mesh based on extension
  if (!node->meshPath.empty()) {
    size_t dotPos = node->meshPath.find_last_of('.');
    std::string ext =
        (dotPos != std::string::npos) ? node->meshPath.substr(dotPos) : "";

    if (ext == ".mesh") {
      std::vector<Vertex> vertices;
      std::vector<unsigned int> indices;
      if (MeshExporter::ImportFromFile(node->meshPath, vertices, indices)) {
        // Use the material we loaded (or created default)
        if (!node->material) {
          node->material = std::make_shared<Material>();
        }
        node->mesh = std::make_shared<Mesh>(vertices, indices, node->material);

        // Calculate bounding radius from vertices
        float maxDist = 0.0f;
        for (const Vertex &v : vertices) {
          float dist = v.Position.Length();
          if (dist > maxDist)
            maxDist = dist;
        }
        node->boundingRadius = maxDist;
      }
    } else if (ext == ".obj") {
      node->model = std::make_shared<Model>(node->meshPath);
      // Simplified bounding radius for models
      node->boundingRadius = 1.5f;
    }
  } else {
    // No mesh - use small default radius
    node->boundingRadius = 0.5f;
  }
}
