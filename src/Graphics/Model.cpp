#include "Model.h"
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <iostream>

Model::Model(const std::string &path) { LoadModel(path); }

void Model::Draw(Shader &shader) {
  for (unsigned int i = 0; i < meshes.size(); i++)
    meshes[i].Draw(shader);
}

void Model::LoadModel(const std::string &path) {
  Assimp::Importer importer;
  const aiScene *scene = importer.ReadFile(
      path, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenNormals |
                aiProcess_CalcTangentSpace);

  if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE ||
      !scene->mRootNode) {
    std::cerr << "ERROR::ASSIMP::" << importer.GetErrorString() << std::endl;
    return;
  }

  // Extract directory from path
  directory = path.substr(0, path.find_last_of('/'));

  // Process scene nodes recursively
  ProcessNode(scene->mRootNode, scene);
}

void Model::ProcessNode(aiNode *node, const aiScene *scene) {
  // Process all meshes in this node
  for (unsigned int i = 0; i < node->mNumMeshes; i++) {
    aiMesh *mesh = scene->mMeshes[node->mMeshes[i]];
    meshes.push_back(ProcessMesh(mesh, scene));
  }

  // Process all child nodes recursively
  for (unsigned int i = 0; i < node->mNumChildren; i++) {
    ProcessNode(node->mChildren[i], scene);
  }
}

Mesh Model::ProcessMesh(aiMesh *mesh, const aiScene *scene) {
  std::vector<Vertex> vertices;
  std::vector<unsigned int> indices;
  std::vector<std::shared_ptr<Texture>> textures;

  // Process vertices
  for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
    Vertex vertex;

    // Position
    vertex.Position =
        Vec3(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z);

    // Normals
    if (mesh->HasNormals()) {
      vertex.Normal =
          Vec3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);
    } else {
      vertex.Normal = Vec3(0.0f, 0.0f, 0.0f);
    }

    // Texture Coordinates
    if (mesh->mTextureCoords[0]) {
      vertex.TexCoords =
          Vec2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);
    } else {
      vertex.TexCoords = Vec2(0.0f, 0.0f);
    }

    vertices.push_back(vertex);
  }

  // Process indices
  for (unsigned int i = 0; i < mesh->mNumFaces; i++) {
    aiFace face = mesh->mFaces[i];
    for (unsigned int j = 0; j < face.mNumIndices; j++)
      indices.push_back(face.mIndices[j]);
  }

  // Process material
  std::shared_ptr<Material> material = std::make_shared<Material>();
  if (mesh->mMaterialIndex >= 0) {
    aiMaterial *aiMat = scene->mMaterials[mesh->mMaterialIndex];
    material = LoadMaterial(aiMat);
  }

  return Mesh(vertices, indices, material);
}

std::shared_ptr<Material> Model::LoadMaterial(aiMaterial *mat) {
  std::shared_ptr<Material> material = std::make_shared<Material>();
  aiString str;

  // 1. Diffuse Color
  aiColor3D color(0.f, 0.f, 0.f);
  if (mat->Get(AI_MATKEY_COLOR_DIFFUSE, color) == AI_SUCCESS) {
    material->diffuseColor = Vec3(color.r, color.g, color.b);
  }

  // 2. Specular Color
  if (mat->Get(AI_MATKEY_COLOR_SPECULAR, color) == AI_SUCCESS) {
    material->specularColor = Vec3(color.r, color.g, color.b);
  }

  // 3. Shininess
  float shininess;
  if (mat->Get(AI_MATKEY_SHININESS, shininess) == AI_SUCCESS) {
    material->shininess = shininess;
  }

  // 4. Diffuse Texture
  if (mat->GetTextureCount(aiTextureType_DIFFUSE) > 0) {
    mat->GetTexture(aiTextureType_DIFFUSE, 0, &str);
    std::string filename = std::string(str.C_Str());
    std::string fullPath = directory + "/" + filename;
    material->diffuseTexture = std::make_shared<Texture>(fullPath);
  }

  return material;
}
