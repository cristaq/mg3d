#include "Core/Window.h"
#include "Graphics/Camera.h"
#include "Graphics/Mesh.h"
#include "Graphics/Model.h"
#include "Graphics/Shader.h"
#include "Graphics/Texture.h"
#include "Math/Math.h"
#include <GLFW/glfw3.h>
#include <glad/glad.h>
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

  // Create cube with INDEXED DRAWING (24 vertices, 36 indices)
  // Vertices are SHARED between triangles!
  std::vector<Vertex> vertices = {
      // Front face (4 vertices)
      {{-0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}}, // 0
      {{0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},  // 1
      {{0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},   // 2
      {{-0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},  // 3

      // Back face (4 vertices)
      {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}}, // 4
      {{-0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},  // 5
      {{0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}},   // 6
      {{0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},  // 7

      // Top face (4 vertices)
      {{-0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}}, // 8
      {{-0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},  // 9
      {{0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},   // 10
      {{0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},  // 11

      // Bottom face (4 vertices)
      {{-0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}}, // 12
      {{0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f}},  // 13
      {{0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f}},   // 14
      {{-0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f}},  // 15

      // Right face (4 vertices)
      {{0.5f, -0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}}, // 16
      {{0.5f, 0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},  // 17
      {{0.5f, 0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},   // 18
      {{0.5f, -0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},  // 19

      // Left face (4 vertices)
      {{-0.5f, -0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}}, // 20
      {{-0.5f, -0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},  // 21
      {{-0.5f, 0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},   // 22
      {{-0.5f, 0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}}   // 23
  };

  // INDICES: Tell OpenGL which vertices to use for each triangle
  // Each face = 2 triangles = 6 indices
  std::vector<unsigned int> indices = {         // Front face
                                       0, 1, 2, // Triangle 1
                                       2, 3, 0, // Triangle 2

                                       // Back face
                                       4, 5, 6, 6, 7, 4,

                                       // Top face
                                       8, 9, 10, 10, 11, 8,

                                       // Bottom face
                                       12, 13, 14, 14, 15, 12,

                                       // Right face
                                       16, 17, 18, 18, 19, 16,

                                       // Left face
                                       20, 21, 22, 22, 23, 20};

  // Load texture from assets/image.png
  auto imageTexture = std::make_shared<Texture>("assets/image.png");
  std::vector<std::shared_ptr<Texture>> textures = {imageTexture};

  Mesh cubeMesh(vertices, indices, textures);

  // Create MINIMAL CUBE with only 8 vertices!
  // Each vertex uses the same normal (we accept wrong lighting)
  Vec3 sharedNormal = Vec3(1.0f, 1.0f, 1.0f).Normalize(); // Arbitrary normal
  std::vector<Vertex> minimalVertices = {
      {{-0.5f, -0.5f, -0.5f},
       sharedNormal,
       {0.0f, 0.0f}}, // 0: back-bottom-left
      {{0.5f, -0.5f, -0.5f},
       sharedNormal,
       {1.0f, 0.0f}},                                    // 1: back-bottom-right
      {{0.5f, 0.5f, -0.5f}, sharedNormal, {1.0f, 1.0f}}, // 2: back-top-right
      {{-0.5f, 0.5f, -0.5f}, sharedNormal, {0.0f, 1.0f}}, // 3: back-top-left
      {{-0.5f, -0.5f, 0.5f},
       sharedNormal,
       {0.0f, 0.0f}}, // 4: front-bottom-left
      {{0.5f, -0.5f, 0.5f},
       sharedNormal,
       {1.0f, 0.0f}},                                   // 5: front-bottom-right
      {{0.5f, 0.5f, 0.5f}, sharedNormal, {1.0f, 1.0f}}, // 6: front-top-right
      {{-0.5f, 0.5f, 0.5f}, sharedNormal, {0.0f, 1.0f}} // 7: front-top-left
  };

  // Indices reference the 8 vertices to form 12 triangles
  std::vector<unsigned int> minimalIndices = {// Front face
                                              4, 5, 6, 6, 7, 4,
                                              // Back face
                                              1, 0, 3, 3, 2, 1,
                                              // Top face
                                              7, 6, 2, 2, 3, 7,
                                              // Bottom face
                                              0, 1, 5, 5, 4, 0,
                                              // Right face
                                              5, 1, 2, 2, 6, 5,
                                              // Left face
                                              0, 4, 7, 7, 3, 0};

  Mesh minimalCubeMesh(minimalVertices, minimalIndices, textures);

  // Load imported model from OBJ file
  std::cout << "Loading model..." << std::endl;
  Model importedModel("assets/cube.obj");
  std::cout << "Model loaded successfully!" << std::endl;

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
        camera.Zoom, (float)window.GetWidth() / (float)window.GetHeight(), 0.1f,
        100.0f);
    Mat4 view = camera.GetViewMatrix();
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

    // Draw MANUAL CUBE (left, 24 vertices - correct normals per face)
    Mat4 manualCubeModel = Mat4::Translate(Vec3(-2.5f, 0.0f, 0.0f));
    glUniformMatrix4fv(modelLoc, 1, GL_TRUE, manualCubeModel.elements);
    cubeMesh.Draw(shader);

    // Draw MINIMAL CUBE (center, ONLY 8 vertices! - shared normals)
    Mat4 minimalCubeModel = Mat4::Identity(); // Center (0, 0, 0)
    glUniformMatrix4fv(modelLoc, 1, GL_TRUE, minimalCubeModel.elements);
    minimalCubeMesh.Draw(shader);

    // Draw IMPORTED MODEL (right, loaded from OBJ file)
    Mat4 importedCubeModel = Mat4::Translate(Vec3(2.5f, 0.0f, 0.0f));
    glUniformMatrix4fv(modelLoc, 1, GL_TRUE, importedCubeModel.elements);
    importedModel.Draw(shader);

    window.Update();
  }

  return 0;
}

void processInput(GLFWwindow *window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    glfwSetWindowShouldClose(window, true);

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

void mouse_callback(GLFWwindow *window, double xposIn, double yposIn) {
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
