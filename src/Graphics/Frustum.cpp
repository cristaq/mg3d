#include "Frustum.h"
#include <cmath>
#include <iostream>

void Frustum::ExtractFromMatrix(const Mat4 &vp) {
  // Extract 6 planes from view-projection matrix
  // Using Gribb-Hartmann method

  const float *m = vp.elements;

  // Left plane: row4 + row1
  planes[0].normal.x = m[3] + m[0];
  planes[0].normal.y = m[7] + m[4];
  planes[0].normal.z = m[11] + m[8];
  planes[0].distance = m[15] + m[12];

  // Right plane: row4 - row1
  planes[1].normal.x = m[3] - m[0];
  planes[1].normal.y = m[7] - m[4];
  planes[1].normal.z = m[11] - m[8];
  planes[1].distance = m[15] - m[12];

  // Bottom plane: row4 + row2
  planes[2].normal.x = m[3] + m[1];
  planes[2].normal.y = m[7] + m[5];
  planes[2].normal.z = m[11] + m[9];
  planes[2].distance = m[15] + m[13];

  // Top plane: row4 - row2
  planes[3].normal.x = m[3] - m[1];
  planes[3].normal.y = m[7] - m[5];
  planes[3].normal.z = m[11] - m[9];
  planes[3].distance = m[15] - m[13];

  // Near plane: row4 + row3
  planes[4].normal.x = m[3] + m[2];
  planes[4].normal.y = m[7] + m[6];
  planes[4].normal.z = m[11] + m[10];
  planes[4].distance = m[15] + m[14];

  // Far plane: row4 - row3
  planes[5].normal.x = m[3] - m[2];
  planes[5].normal.y = m[7] - m[6];
  planes[5].normal.z = m[11] - m[10];
  planes[5].distance = m[15] - m[14];

  // Normalize all planes
  for (int i = 0; i < 6; i++) {
    float length = planes[i].normal.Length();
    planes[i].normal = planes[i].normal / length;
    planes[i].distance /= length;
  }
}

bool Frustum::ContainsSphere(const Vec3 &center, float radius) const {
  // Test sphere against all 6 planes
  for (int i = 0; i < 6; i++) {
    float distance = planes[i].DistanceToPoint(center);

    // If sphere is completely behind this plane, it's outside
    if (distance < -radius) {
      std::cout << "Sphere is outside of plane " << i << std::endl;
      return false;
    }
  }

  // Sphere is inside or intersecting frustum
  return true;
}
