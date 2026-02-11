#pragma once

#include "Math/Vec3.h"
#include "Shader.h"
#include "Texture.h"
#include <memory>

struct Material {
  std::shared_ptr<Texture> diffuseTexture;
  Vec3 diffuseColor;
  Vec3 specularColor;
  float shininess;

  Material();
  void Bind(Shader &shader);
  void Unbind();
};
