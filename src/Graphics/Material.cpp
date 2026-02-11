#include "Material.h"

Material::Material()
    : diffuseTexture(nullptr), diffuseColor(1.0f, 1.0f, 1.0f),
      specularColor(0.5f, 0.5f, 0.5f), shininess(32.0f) {}

void Material::Bind(Shader &shader) {
  if (diffuseTexture) {
    diffuseTexture->Bind(0);
    shader.SetUniform1i("material.diffuse", 0);
  }

  shader.SetUniform3f("material.specular", specularColor.x, specularColor.y,
                      specularColor.z);
  shader.SetUniform1f("material.shininess", shininess);
}

void Material::Unbind() {
  if (diffuseTexture)
    diffuseTexture->Unbind();
}
