#pragma once

#include "Mesh.h"
#include "Shader.h"
#include <memory>
#include <string>
#include <vector>

// Forward declarations for Assimp types
struct aiNode;
struct aiScene;
struct aiMesh;
struct aiMaterial;

class Model {
public:
  Model(const std::string &path);
  void Draw(Shader &shader);

private:
  // Model Data
  std::vector<Mesh> meshes;
  std::string directory;

  // Loading functions
  void LoadModel(const std::string &path);
  void ProcessNode(aiNode *node, const aiScene *scene);
  Mesh ProcessMesh(aiMesh *mesh, const aiScene *scene);
  std::vector<std::shared_ptr<Texture>> LoadMaterialTextures(aiMaterial *mat,
                                                             unsigned int type);
};
