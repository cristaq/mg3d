#pragma once
#include "../Graphics/Camera.h"

struct GLFWwindow;

// Global Camera and Input Variables
extern Camera camera;
extern float lastX;
extern float lastY;
extern bool firstMouse;
extern float deltaTime;
extern float lastFrame;
extern bool uiMode;

// Input Callbacks
void processInput(GLFWwindow *window);
void mouse_callback(GLFWwindow *window, double xposIn, double yposIn);
