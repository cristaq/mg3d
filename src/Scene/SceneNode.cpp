#include "SceneNode.h"
#include "Graphics/Frustum.h"
#include <algorithm>
#include <glad/glad.h>

SceneNode::SceneNode()
    : position(0, 0, 0), rotation(0, 0, 0), scale(1, 1, 1), parent(nullptr),
      boundingRadius(1.0f) {} // Default radius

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

Vec3 SceneNode::GetWorldCenter() const {
  Mat4 worldTransform = GetWorldTransform();
  // Extract translation from matrix (elements 12, 13, 14)
  return Vec3(worldTransform.elements[12], worldTransform.elements[13],
              worldTransform.elements[14]);
}

float SceneNode::GetWorldRadius() const {
  // Get maximum scale component from this node
  float maxScale = scale.x;
  if (scale.y > maxScale)
    maxScale = scale.y;
  if (scale.z > maxScale)
    maxScale = scale.z;

  // Recursively accumulate ALL parent scales (not just immediate parent!)
  if (parent) {
    float parentMaxScale = parent->scale.x;
    if (parent->scale.y > parentMaxScale)
      parentMaxScale = parent->scale.y;
    if (parent->scale.z > parentMaxScale)
      parentMaxScale = parent->scale.z;

    // Recursively get parent's world scale (includes grandparents, etc.)
    if (parent->parent) {
      parentMaxScale *= parent->GetWorldRadius() / parent->boundingRadius;
    }

    maxScale *= parentMaxScale;
  }

  return boundingRadius * maxScale;
}

void SceneNode::Draw(Shader &shader, const Mat4 &parentTransform,
                     const Frustum *frustum) {
  // Calculate world transform
  Mat4 worldTransform = parentTransform * GetLocalTransform();

  // FRUSTUM CULLING CHECK
  bool parentVisible = true;
  if (frustum) {
    // Extract world center directly from transform (avoid redundant recursion)
    Vec3 worldCenter(worldTransform.elements[12], worldTransform.elements[13],
                     worldTransform.elements[14]);

    // Extract world scale from transform matrix columns (avoid recursion!)
    // Scale is the length of the basis vectors (first 3 columns)
    Vec3 col0(worldTransform.elements[0], worldTransform.elements[1],
              worldTransform.elements[2]); // Right vector
    Vec3 col1(worldTransform.elements[4], worldTransform.elements[5],
              worldTransform.elements[6]); // Up vector
    Vec3 col2(worldTransform.elements[8], worldTransform.elements[9],
              worldTransform.elements[10]); // Forward vector

    float scaleX = col0.Length();
    float scaleY = col1.Length();
    float scaleZ = col2.Length();
    float maxScale = std::max({scaleX, scaleY, scaleZ});

    float worldRadius = boundingRadius * maxScale;

    if (!frustum->ContainsSphere(worldCenter, worldRadius)) {
      // Parent is outside frustum - skip drawing parent, but still test
      // children!
      parentVisible = false;
    }
  }

  // Draw this node only if visible
  if (parentVisible) {
    // Set model matrix uniform
    int modelLoc = shader.GetUniformLocation("model");
    glUniformMatrix4fv(modelLoc, 1, GL_TRUE, worldTransform.elements);

    // Draw this node's mesh/model
    if (mesh) {
      mesh->Draw(shader);
    } else if (model) {
      model->Draw(shader);
    }
  }

  // Always test children individually (they might be visible even if parent
  // isn't!)
  for (SceneNode *child : children) {
    child->Draw(shader, worldTransform, frustum);
  }
}
