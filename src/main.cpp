#include "Core/Input.h"
#include "Core/Window.h"
#include "Graphics/Camera.h"
#include "Graphics/Frustum.h" // Frustum culling
#include "Graphics/Mesh.h"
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

Camera camera(Vec3(0.0f, 0.0f, 10.0f));
float lastX = 400.0f; // Center of screen
float lastY = 300.0f;
bool firstMouse = true;
float deltaTime = 0.0f;
float lastFrame = 0.0f;
bool uiMode = false; // false = camera control, true = UI interaction

int main() {
  Window window(800, 600, "MG3D Graphics Engine");

  glfwSetCursorPosCallback(window.GetNativeWindow(), mouse_callback);
  glfwSetInputMode(window.GetNativeWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);

  Shader shader("shaders/phong.vert", "shaders/phong.frag");

  SceneNode *sceneRoot =
      SceneLoader::LoadFromFile("scenes/hierarchy_example.xml");

  if (!sceneRoot) {
    std::cerr << "Failed to load scene!" << std::endl;
    return -1;
  }

  shader.Bind();

  shader.SetUniform3f("light.position", camera.Position.x, camera.Position.y,
                      camera.Position.z);
  shader.SetUniform3f("light.ambient", 0.3f, 0.3f, 0.3f);
  shader.SetUniform3f("light.diffuse", 0.8f, 0.8f, 0.8f);
  shader.SetUniform3f("light.specular", 1.0f, 1.0f, 1.0f);

  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO &io = ImGui::GetIO();
  ImGui::StyleColorsDark();

  ImGui_ImplGlfw_InitForOpenGL(window.GetNativeWindow(), true);
  ImGui_ImplOpenGL3_Init("#version 330");

  glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
  glEnable(GL_DEPTH_TEST);

  while (!window.ShouldClose()) {
    // Per-frame time logic
    float currentFrame = static_cast<float>(glfwGetTime());
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;

    processInput(window.GetNativeWindow());

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    Mat4 projection = Mat4::Perspective(
        45.0f, (float)window.GetWidth() / (float)window.GetHeight(), 0.1f,
        100.0f);
    Mat4 view = camera.GetViewMatrix();
    Mat4 viewProjection = projection * view;

    Frustum frustum;
    frustum.ExtractFromMatrix(viewProjection);

    shader.Bind();
    int modelLoc = shader.GetUniformLocation("model");
    int viewLoc = shader.GetUniformLocation("view");
    int projLoc = shader.GetUniformLocation("projection");

    glUniformMatrix4fv(viewLoc, 1, GL_TRUE, view.elements);
    glUniformMatrix4fv(projLoc, 1, GL_TRUE, projection.elements);
    shader.SetUniform3f("viewPos", camera.Position.x, camera.Position.y,
                        camera.Position.z);

    sceneRoot->Draw(shader, Mat4::Identity(), &frustum);

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("Controls");
    ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
    ImGui::Text("Camera: (%.1f, %.1f, %.1f)", camera.Position.x,
                camera.Position.y, camera.Position.z);
    if (ImGui::Button("Reset Camera")) {
      camera = Camera(Vec3(0, 2, 5));
    }
    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    window.Update();
  }

  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();

  return 0;
}
