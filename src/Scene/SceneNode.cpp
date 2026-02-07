#include "SceneNode.h"
#include <glad/glad.h>

SceneNode::SceneNode()
    : position(0, 0, 0), rotation(0, 0, 0), scale(1, 1, 1), parent(nullptr) {}

SceneNode::~SceneNode() {
  // Delete all children
  for (SceneNode *child : children) {
    delete child;
  }
}

void SceneNode::AddChild(SceneNode *child) {
  if (child) {
    child->parent = this;
    children.push_back(child);
  }
}

Mat4 SceneNode::GetLocalTransform() const {
  // Build transform from position, rotation, scale
  Mat4 translation = Mat4::Translate(position);
  Mat4 rotationX = Mat4::RotateX(rotation.x * 3.14159f / 180.0f);
  Mat4 rotationY = Mat4::RotateY(rotation.y * 3.14159f / 180.0f);
  Mat4 rotationZ = Mat4::RotateZ(rotation.z * 3.14159f / 180.0f);
  Mat4 scaleMatrix = Mat4::Scale(scale);

  return translation * rotationY * rotationX * rotationZ * scaleMatrix;
}

Mat4 SceneNode::GetWorldTransform() const {
  Mat4 localTransform = GetLocalTransform();

  if (parent) {
    // Cascade: Parent world transform × Local transform
    return parent->GetWorldTransform() * localTransform;
  }

  return localTransform; // Root node
}

void SceneNode::Draw(Shader &shader, const Mat4 &parentTransform) {
  // Calculate world transform
  Mat4 worldTransform = parentTransform * GetLocalTransform();

  // Set model matrix uniform
  int modelLoc = shader.GetUniformLocation("model");
  glUniformMatrix4fv(modelLoc, 1, GL_TRUE, worldTransform.elements);

  // Draw this node's mesh/model
  if (mesh) {
    mesh->Draw(shader);
  } else if (model) {
    model->Draw(shader);
  }

  // Recursively draw children
  for (SceneNode *child : children) {
    child->Draw(shader, worldTransform);
  }
}
