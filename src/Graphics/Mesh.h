#pragma once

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
  std::vector<std::shared_ptr<Texture>> textures;

  Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices,
       std::vector<std::shared_ptr<Texture>> textures);
  void Draw(Shader &shader);

private:
  // Render data
  unsigned int VAO, VBO, EBO;
  void setupMesh();
};
