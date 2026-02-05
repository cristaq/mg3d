#pragma once
#include <cmath>
#include <iostream>

struct Vec2 {
  float x, y;

  Vec2() : x(0.0f), y(0.0f) {}
  Vec2(float x, float y) : x(x), y(y) {}

  Vec2 operator+(const Vec2 &other) const {
    return Vec2(x + other.x, y + other.y);
  }
  Vec2 operator-(const Vec2 &other) const {
    return Vec2(x - other.x, y - other.y);
  }
  Vec2 operator*(float scalar) const { return Vec2(x * scalar, y * scalar); }

  float Dot(const Vec2 &other) const { return x * other.x + y * other.y; }

  float Length() const { return std::sqrt(x * x + y * y); }

  Vec2 Normalize() const {
    float len = Length();
    return (len > 0) ? Vec2(x / len, y / len) : Vec2(0, 0);
  }
};
