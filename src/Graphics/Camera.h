#pragma once

#include "Math/Math.h"

enum Camera_Movement { FORWARD, BACKWARD, LEFT, RIGHT, UP, DOWN };

// Default camera values
const float YAW = -90.0f;
const float PITCH = 0.0f;
const float SPEED = 2.5f;
const float SENSITIVITY = 0.1f;
const float ZOOM = 45.0f;

class Camera {
public:
  // Camera Attributes
  Vec3 Position;
  Vec3 Front;
  Vec3 Up;
  Vec3 Right;
  Vec3 WorldUp;

  // Euler Angles
  float Yaw;
  float Pitch;

  // Camera options
  float MovementSpeed;
  float MouseSensitivity;
  float Zoom;

  // Rotation limits
  float LimitUp;
  float LimitDown;

  // Constructor with vectors
  Camera(Vec3 position = Vec3(0.0f, 0.0f, 0.0f),
         Vec3 up = Vec3(0.0f, 1.0f, 0.0f), float yaw = YAW,
         float pitch = PITCH);

  // Returns the view matrix calculated using Euler Angles and the LookAt Matrix
  Mat4 GetViewMatrix();

  // Processes input received from keyboard
  void ProcessKeyboard(Camera_Movement direction, float deltaTime);

  // Processes input received from mouse movement
  void ProcessMouseMovement(float xoffset, float yoffset,
                            bool constrainPitch = true);

  // Processes input received from a mouse scroll-wheel event
  void ProcessMouseScroll(float yoffset);

  // Rotate camera around specific axes
  void RotateOX(float deltaAngle);
  void RotateOY(float deltaAngle);
  void RotateOZ(float deltaAngle);

  // Update camera speed
  void UpdateSpeed(float offset);

private:
  // Calculates the front vector from the Camera's (updated) Euler Angles
  void updateCameraVectors();
};
