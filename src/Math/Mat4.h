#pragma once
#include "Vec3.h"
#include "Vec4.h"
#include <cmath>
#include <cstring>

#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

// Row-major 4x4 Matrix
struct Mat4 {
  float elements[16];

  Mat4() { std::memset(elements, 0, 16 * sizeof(float)); }

  static Mat4 Identity() {
    Mat4 res;
    res.elements[0] = 1.0f;
    res.elements[5] = 1.0f;
    res.elements[10] = 1.0f;
    res.elements[15] = 1.0f;
    return res;
  }

  static Mat4 Translate(const Vec3 &translation) {
    Mat4 res = Identity();
    res.elements[3] = translation.x; // Col 4, Row 1
    res.elements[7] = translation.y;
    res.elements[11] = translation.z;
    return res;
  }

  // Rotation around X axis (pitch), angle in radians
  static Mat4 RotateX(float angle) {
    Mat4 res = Identity();
    float c = std::cos(angle);
    float s = std::sin(angle);

    res.elements[5] = c;  // [1][1]
    res.elements[6] = s;  // [2][1]
    res.elements[9] = -s; // [1][2]
    res.elements[10] = c; // [2][2]
    return res;
  }

  // Rotation around Y axis (yaw), angle in radians
  static Mat4 RotateY(float angle) {
    Mat4 res = Identity();
    float c = std::cos(angle);
    float s = std::sin(angle);

    res.elements[0] = c;  // [0][0]
    res.elements[2] = -s; // [2][0]
    res.elements[8] = s;  // [0][2]
    res.elements[10] = c; // [2][2]
    return res;
  }

  // Rotation around Z axis (roll), angle in radians
  static Mat4 RotateZ(float angle) {
    Mat4 res = Identity();
    float c = std::cos(angle);
    float s = std::sin(angle);

    res.elements[0] = c;  // [0][0]
    res.elements[1] = -s; // [1][0]
    res.elements[4] = s;  // [0][1]
    res.elements[5] = c;  // [1][1]
    return res;
  }

  // Scale matrix
  static Mat4 Scale(const Vec3 &scale) {
    Mat4 res = Identity();
    res.elements[0] = scale.x;
    res.elements[5] = scale.y;
    res.elements[10] = scale.z;
    return res;
  }

  // Perspective Projection
  static Mat4 Perspective(float fov, float aspectRatio, float nearPlane,
                          float farPlane) {
    Mat4 res;
    float tanHalfFov = std::tan((fov / 2.0f) * (M_PI / 180.0f));

    res.elements[0] = 1.0f / (aspectRatio * tanHalfFov);
    res.elements[5] = 1.0f / tanHalfFov;
    res.elements[10] = -(farPlane + nearPlane) / (farPlane - nearPlane);
    res.elements[11] = -(2.0f * farPlane * nearPlane) / (farPlane - nearPlane);
    res.elements[14] = -1.0f;

    return res;
  }

  static Mat4 LookAt(const Vec3 &eye, const Vec3 &center, const Vec3 &up) {
    Vec3 f = (center - eye).Normalize();
    Vec3 s = f.Cross(up).Normalize();
    Vec3 u = s.Cross(f).Normalize();

    Mat4 res = Identity();

    // Row-major layout for view matrix
    // Row 0: Right vector (s) and translation
    res.elements[0] = s.x;
    res.elements[1] = s.y;
    res.elements[2] = s.z;
    res.elements[3] = -s.Dot(eye);

    // Row 1: Up vector (u) and translation
    res.elements[4] = u.x;
    res.elements[5] = u.y;
    res.elements[6] = u.z;
    res.elements[7] = -u.Dot(eye);

    // Row 2: -Forward vector (-f) and translation
    res.elements[8] = -f.x;
    res.elements[9] = -f.y;
    res.elements[10] = -f.z;
    res.elements[11] = f.Dot(eye);

    // Row 3: Stays as [0, 0, 0, 1] from Identity()

    return res;
  }

  // Basic Multiply
  Mat4 operator*(const Mat4 &other) const {
    Mat4 res;
    for (int row = 0; row < 4; row++) {
      for (int col = 0; col < 4; col++) {
        float sum = 0.0f;
        for (int e = 0; e < 4; e++) {
          // Row-major vs Col-major needs care depending on convention
          // Simple Row * Col implementation:
          // This is for (Row * Col) if indices are row centric
          // To keep it simple for now, we assume [row * 4 + col] indexing
          // Actually, let's implement standard multiplication

          // Accessing element at (row, col) => elements[row * 4 + col]
          float a = elements[row * 4 + e];
          float b = other.elements[e * 4 + col];
          sum += a * b;
        }
        res.elements[row * 4 + col] = sum;
      }
    }
    return res;
  }
};
