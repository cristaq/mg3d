#include "Material.h"

Material::Material()
    : diffuseTexture(nullptr), diffuseColor(1.0f, 1.0f, 1.0f),
      specularColor(0.5f, 0.5f, 0.5f), shininess(32.0f) {}

void Material::Bind(Shader &shader) {
  // Bind Diffuse Texture (Unit 0)
  if (diffuseTexture) {
    diffuseTexture->Bind(0);
    // Standard names for Phong shader
    shader.SetUniform1i("material.diffuse", 0);
  }

  // Set Material Properties (Colors & Shininess)
  shader.SetUniform3f("material.specular", specularColor.x, specularColor.y,
                      specularColor.z);
  shader.SetUniform1f("material.shininess", shininess);
}

void Material::Unbind() {
  if (diffuseTexture)
    diffuseTexture->Unbind();
}
