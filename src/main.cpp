#include "Core/Window.h"
#include "Graphics/Camera.h"
#include "Graphics/Frustum.h" // Frustum culling
#include "Graphics/Mesh.h"
#include "Graphics/MeshExporter.h"
#include "Graphics/Model.h"
#include "Graphics/Shader.h"
#include "Graphics/Texture.h"
#include "Math/Math.h"
#include "Scene/SceneLoader.h" // Updated to hierarchical loader
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <iostream>
#include <memory>
#include <vector>

// Global Camera and Input Variables
Camera camera(Vec3(0.0f, 0.0f, 10.0f)); // Moved back from 3 to 10 units
float lastX = 400.0f;                   // Center of screen
float lastY = 300.0f;
bool firstMouse = true;
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// UI Mode Toggle
bool uiMode = false; // false = camera control, true = UI interaction

// Callbacks
void processInput(GLFWwindow *window);
void mouse_callback(GLFWwindow *window, double xposIn, double yposIn);
void scroll_callback(GLFWwindow *window, double xoffset, double yoffset);

int main() {
  Window window(800, 600, "MG3D Graphics Engine");

  // Setup Input Callbacks
  glfwSetCursorPosCallback(window.GetNativeWindow(), mouse_callback);
  glfwSetScrollCallback(window.GetNativeWindow(), scroll_callback);
  glfwSetInputMode(window.GetNativeWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);

  // Load Phong lighting shaders
  Shader shader("shaders/phong.vert", "shaders/phong.frag");

  // === EXPORT MINIMAL CUBE FOR DEMONSTRATION ===
  // Create 8-vertex cube and export it
  Vec3 sharedNormal = Vec3(1.0f, 1.0f, 1.0f).Normalize();
  std::vector<Vertex> minimalVertices = {
      {{-0.5f, -0.5f, -0.5f}, sharedNormal, {0.0f, 0.0f}}, // 0
      {{0.5f, -0.5f, -0.5f}, sharedNormal, {1.0f, 0.0f}},  // 1
      {{0.5f, 0.5f, -0.5f}, sharedNormal, {1.0f, 1.0f}},   // 2
      {{-0.5f, 0.5f, -0.5f}, sharedNormal, {0.0f, 1.0f}},  // 3
      {{-0.5f, -0.5f, 0.5f}, sharedNormal, {0.0f, 0.0f}},  // 4
      {{0.5f, -0.5f, 0.5f}, sharedNormal, {1.0f, 0.0f}},   // 5
      {{0.5f, 0.5f, 0.5f}, sharedNormal, {1.0f, 1.0f}},    // 6
      {{-0.5f, 0.5f, 0.5f}, sharedNormal, {0.0f, 1.0f}}    // 7
  };

  std::vector<unsigned int> minimalIndices = {
      4, 5, 6, 6, 7, 4, // Front
      1, 0, 3, 3, 2, 1, // Back
      7, 6, 2, 2, 3, 7, // Top
      0, 1, 5, 5, 4, 0, // Bottom
      5, 1, 2, 2, 6, 5, // Right
      0, 4, 7, 7, 3, 0  // Left
  };

  // Export the 8-vertex cube to a file (do this once)
  MeshExporter::ExportToFile("assets/cube_minimal.mesh", minimalVertices,
                             minimalIndices);

  // === LOAD HIERARCHICAL SCENE FROM XML ===
  SceneNode *sceneRoot =
      SceneLoader::LoadFromFile("scenes/hierarchy_example.xml");

  if (!sceneRoot) {
    std::cerr << "Failed to load scene!" << std::endl;
    return -1;
  }

  // Setup lighting uniforms
  shader.Bind();

  // Light properties
  shader.SetUniform3f("light.position", 2.0f, 4.0f, 6.0f); // Light position
  shader.SetUniform3f("light.ambient", 0.3f, 0.3f, 0.3f); // Ambient (dark gray)
  shader.SetUniform3f("light.diffuse", 0.8f, 0.8f,
                      0.8f); // Diffuse (bright white)
  shader.SetUniform3f("light.specular", 1.0f, 1.0f,
                      1.0f); // Specular (pure white)

  // Material properties
  shader.SetUniform1i("material.diffuse", 0);                 // Texture unit 0
  shader.SetUniform3f("material.specular", 0.5f, 0.5f, 0.5f); // Specular color
  shader.SetUniform1f("material.shininess", 32.0f);           // Shininess

  // === INITIALIZE IMGUI ===
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO &io = ImGui::GetIO();
  ImGui::StyleColorsDark();

  // Setup ImGui backends
  ImGui_ImplGlfw_InitForOpenGL(window.GetNativeWindow(), true);
  ImGui_ImplOpenGL3_Init("#version 330");

  glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
  glEnable(GL_DEPTH_TEST);

  while (!window.ShouldClose()) {
    // Per-frame time logic
    float currentFrame = static_cast<float>(glfwGetTime());
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;

    // Input
    processInput(window.GetNativeWindow());

    // Render
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Setup transformation matrices
    Mat4 projection = Mat4::Perspective(
        45.0f, (float)window.GetWidth() / (float)window.GetHeight(), 0.1f,
        100.0f);
    Mat4 view = camera.GetViewMatrix();
    Mat4 viewProjection = projection * view;

    // Extract frustum for culling
    Frustum frustum;
    frustum.ExtractFromMatrix(viewProjection);

    Mat4 modelMatrix = Mat4::Identity();

    // Set up shader and matrices
    shader.Bind();
    int modelLoc = shader.GetUniformLocation("model");
    int viewLoc = shader.GetUniformLocation("view");
    int projLoc = shader.GetUniformLocation("projection");

    // Set view and projection (same for all objects)
    glUniformMatrix4fv(viewLoc, 1, GL_TRUE, view.elements);
    glUniformMatrix4fv(projLoc, 1, GL_TRUE, projection.elements);

    // Set camera position for specular lighting
    shader.SetUniform3f("viewPos", camera.Position.x, camera.Position.y,
                        camera.Position.z);

    // Draw hierarchical scene with frustum culling!
    sceneRoot->Draw(shader, Mat4::Identity(), &frustum);

    // === RENDER IMGUI ===
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    // Simple UI window
    ImGui::Begin("Controls");
    ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
    ImGui::Text("Camera: (%.1f, %.1f, %.1f)", camera.Position.x,
                camera.Position.y, camera.Position.z);
    if (ImGui::Button("Reset Camera")) {
      camera = Camera(Vec3(0, 2, 5));
    }
    ImGui::End();

    // Render ImGui
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    window.Update();
  }

  // Cleanup ImGui
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();

  return 0;
}

void processInput(GLFWwindow *window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    glfwSetWindowShouldClose(window, true);

  // Toggle UI mode with Backspace
  static bool backspacePressed = false;
  if (glfwGetKey(window, GLFW_KEY_BACKSPACE) == GLFW_PRESS &&
      !backspacePressed) {
    uiMode = !uiMode;
    backspacePressed = true;

    // Toggle cursor
    if (uiMode) {
      glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
      firstMouse = true; // Reset to avoid jump
    } else {
      glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
      firstMouse = true;
    }
  }
  if (glfwGetKey(window, GLFW_KEY_BACKSPACE) == GLFW_RELEASE) {
    backspacePressed = false;
  }

  // Camera controls only when NOT in UI mode
  if (!uiMode) {
    // Movement
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
      camera.ProcessKeyboard(FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
      camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
      camera.ProcessKeyboard(LEFT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
      camera.ProcessKeyboard(RIGHT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
      camera.ProcessKeyboard(DOWN, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
      camera.ProcessKeyboard(UP, deltaTime);

    // Speed control
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
      camera.UpdateSpeed(0.1f); // Speed up
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
      camera.UpdateSpeed(-0.1f); // Slow down
  }
}

void mouse_callback(GLFWwindow *window, double xposIn, double yposIn) {
  // Only process mouse movement when NOT in UI mode
  if (uiMode)
    return;

  float xpos = static_cast<float>(xposIn);
  float ypos = static_cast<float>(yposIn);

  if (firstMouse) {
    lastX = xpos;
    lastY = ypos;
    firstMouse = false;
  }

  float xoffset = xpos - lastX;
  float yoffset = lastY - ypos;

  lastX = xpos;
  lastY = ypos;

  camera.ProcessMouseMovement(xoffset, yoffset);
}

void scroll_callback(GLFWwindow *window, double xoffset, double yoffset) {
  camera.ProcessMouseScroll(static_cast<float>(yoffset));
}
