#pragma once

#include "Math/Mat4.h"
#include "Math/Vec3.h"


// Plane defined by normal and distance
struct Plane {
  Vec3 normal;
  float distance;

  // Calculate distance from point to plane (positive = in front)
  float DistanceToPoint(const Vec3 &point) const {
    return normal.Dot(point) + distance;
  }
};

// View frustum for culling
class Frustum {
public:
  Plane planes[6]; // Left, Right, Top, Bottom, Near, Far

  // Extract frustum planes from view-projection matrix
  void ExtractFromMatrix(const Mat4 &viewProjection);

  // Test if sphere is inside or intersecting frustum
  bool ContainsSphere(const Vec3 &center, float radius) const;
};
