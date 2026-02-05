#pragma once
#include <cmath>
#include <iostream>

struct Vec4 {
  float x, y, z, w;

  Vec4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
  Vec4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

  Vec4 operator+(const Vec4 &other) const {
    return Vec4(x + other.x, y + other.y, z + other.z, w + other.w);
  }
  Vec4 operator-(const Vec4 &other) const {
    return Vec4(x - other.x, y - other.y, z - other.z, w - other.w);
  }
  Vec4 operator*(float scalar) const {
    return Vec4(x * scalar, y * scalar, z * scalar, w * scalar);
  }

  float Dot(const Vec4 &other) const {
    return x * other.x + y * other.y + z * other.z + w * other.w;
  }

  float Length() const { return std::sqrt(x * x + y * y + z * z + w * w); }

  Vec4 Normalize() const {
    float len = Length();
    return (len > 0) ? Vec4(x / len, y / len, z / len, w / len)
                     : Vec4(0, 0, 0, 0);
  }
};
