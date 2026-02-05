#include "Camera.h"
#include <algorithm>
#include <cmath>

Camera::Camera(Vec3 position, Vec3 up, float yaw, float pitch)
    : Front(Vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(SPEED),
      MouseSensitivity(SENSITIVITY), Zoom(ZOOM), LimitUp(89.0f),
      LimitDown(-89.0f) {
  Position = position;
  WorldUp = up;
  Yaw = yaw;
  Pitch = pitch;
  updateCameraVectors();
}

Mat4 Camera::GetViewMatrix() {
  // Debug: Uncomment to see camera vectors
  // std::cout << "Front: (" << Front.x << ", " << Front.y << ", " << Front.z <<
  // ")" << std::endl; std::cout << "Up: (" << Up.x << ", " << Up.y << ", " <<
  // Up.z << ")" << std::endl; std::cout << "Right: (" << Right.x << ", " <<
  // Right.y << ", " << Right.z << ")" << std::endl;
  // Use WorldUp to prevent roll/tilt effect
  return Mat4::LookAt(Position, Position + Front, WorldUp);
}

void Camera::ProcessKeyboard(Camera_Movement direction, float deltaTime) {
  float velocity = MovementSpeed * deltaTime;
  if (direction == FORWARD)
    Position = Position + Front * velocity;
  if (direction == BACKWARD)
    Position = Position - Front * velocity;
  if (direction == LEFT)
    Position = Position - Right * velocity;
  if (direction == RIGHT)
    Position = Position + Right * velocity;
  if (direction == UP)
    Position = Position + WorldUp * velocity;
  if (direction == DOWN)
    Position = Position - WorldUp * velocity;
}

void Camera::ProcessMouseMovement(float xoffset, float yoffset,
                                  bool constrainPitch) {
  xoffset *= MouseSensitivity;
  yoffset *= MouseSensitivity;

  Yaw += xoffset;
  Pitch += yoffset;

  if (constrainPitch) {
    Pitch = std::clamp(Pitch, LimitDown, LimitUp);
  }

  updateCameraVectors();
}

void Camera::ProcessMouseScroll(float yoffset) {
  Zoom -= yoffset;
  Zoom = std::clamp(Zoom, 1.0f, 90.0f);
}

void Camera::RotateOX(float deltaAngle) {
  Pitch += deltaAngle;
  Pitch = std::clamp(Pitch, LimitDown, LimitUp);
  updateCameraVectors();
}

void Camera::RotateOY(float deltaAngle) {
  Yaw += deltaAngle;
  updateCameraVectors();
}

void Camera::RotateOZ(float deltaAngle) {
  // Roll rotation - not typically used in FPS cameras
  // Could be implemented for flight simulators
}

void Camera::UpdateSpeed(float offset) {
  MovementSpeed += offset;
  MovementSpeed =
      std::max(0.1f, MovementSpeed); // Ensure it doesn't go below 0.1
}

void Camera::updateCameraVectors() {
  // Calculate the new Front vector
  Vec3 front;
  float rYaw = Yaw * (M_PI / 180.0f);
  float rPitch = Pitch * (M_PI / 180.0f);

  front.x = std::cos(rYaw) * std::cos(rPitch);
  front.y = std::sin(rPitch);
  front.z = std::sin(rYaw) * std::cos(rPitch);
  Front = front.Normalize();

  // Re-calculate the Right and Up vector
  Right = Front.Cross(WorldUp).Normalize();
  Up = Right.Cross(Front).Normalize();
}
