#pragma once

#include "../Graphics/Material.h"
#include "../Math/Math.h"
#include "Shader.h"
#include "Texture.h"
#include <memory>
#include <string>
#include <vector>

struct Vertex {
  Vec3 Position;
  Vec3 Normal;
  Vec2 TexCoords;
};

class Mesh {
public:
  // Mesh Data
  std::vector<Vertex> vertices;
  std::vector<unsigned int> indices;
  std::shared_ptr<Material> material;

  Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices,
       std::shared_ptr<Material> material);
  void Draw(Shader &shader);

private:
  // Render data
  unsigned int VAO, VBO, EBO;
  void setupMesh();
};
