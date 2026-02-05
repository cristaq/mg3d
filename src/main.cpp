#include "Core/Window.h"
#include "Graphics/Camera.h"
#include "Graphics/Mesh.h"
#include "Graphics/MeshExporter.h"
#include "Graphics/Model.h"
#include "Graphics/Shader.h"
#include "Graphics/Texture.h"
#include "Math/Math.h"
#include "Scene/SimpleSceneLoader.h"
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

  // === LOAD SCENE FROM XML ===
  std::cout << "\n=== Loading Scene ===" << std::endl;
  std::vector<SceneObject> sceneObjects =
      SimpleSceneLoader::LoadFromFile("scenes/test_scene.xml");

  // Create mesh/texture storage for loaded objects
  struct LoadedObject {
    std::string name;
    std::shared_ptr<Mesh> mesh;   // For .mesh files
    std::shared_ptr<Model> model; // For .obj files
    std::shared_ptr<Texture> texture;
    Mat4 transform;
  };

  std::vector<LoadedObject> loadedObjects;

  // Load meshes and textures for each scene object
  for (const auto &sceneObj : sceneObjects) {
    LoadedObject obj;
    obj.name = sceneObj.name;

    // Build transform matrix
    Mat4 translation = Mat4::Translate(sceneObj.position);
    Mat4 rotationX = Mat4::RotateX(sceneObj.rotation.x * 3.14159f / 180.0f);
    Mat4 rotationY = Mat4::RotateY(sceneObj.rotation.y * 3.14159f / 180.0f);
    Mat4 rotationZ = Mat4::RotateZ(sceneObj.rotation.z * 3.14159f / 180.0f);
    Mat4 scale = Mat4::Scale(sceneObj.scale);
    obj.transform = translation * rotationY * rotationX * rotationZ * scale;

    // Load texture
    if (!sceneObj.texturePath.empty()) {
      obj.texture = std::make_shared<Texture>(sceneObj.texturePath);
    }

    // Load mesh based on file extension
    size_t dotPos = sceneObj.meshPath.find_last_of('.');
    std::string ext =
        (dotPos != std::string::npos) ? sceneObj.meshPath.substr(dotPos) : "";

    if (ext == ".mesh") {
      // Load custom .mesh format
      std::vector<Vertex> vertices;
      std::vector<unsigned int> indices;
      if (MeshExporter::ImportFromFile(sceneObj.meshPath, vertices, indices)) {
        std::vector<std::shared_ptr<Texture>> meshTextures;
        if (obj.texture) {
          meshTextures.push_back(obj.texture);
        }
        obj.mesh = std::make_shared<Mesh>(vertices, indices, meshTextures);
      }
    } else if (ext == ".obj") {
      // Load OBJ with Assimp
      obj.model = std::make_shared<Model>(sceneObj.meshPath);
    }

    loadedObjects.push_back(obj);
    std::cout << "  Loaded: " << obj.name << std::endl;
  }

  std::cout << "=== Scene Loaded! ===" << std::endl << std::endl;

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

    // Draw all loaded scene objects
    for (const auto &obj : loadedObjects) {
      glUniformMatrix4fv(modelLoc, 1, GL_TRUE, obj.transform.elements);

      if (obj.mesh) {
        obj.mesh->Draw(shader);
      } else if (obj.model) {
        obj.model->Draw(shader);
      }
    }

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
