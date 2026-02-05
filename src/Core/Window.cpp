#include "Window.h"
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <iostream>

Window::Window(int width, int height, const std::string &title)
    : m_Width(width), m_Height(height), m_Title(title), m_Window(nullptr) {
  if (!glfwInit()) {
    std::cerr << "Failed to initialize GLFW" << std::endl;
    return;
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  m_Window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
  if (!m_Window) {
    std::cerr << "Failed to create GLFW window" << std::endl;
    glfwTerminate();
    return;
  }

  glfwMakeContextCurrent(m_Window);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cerr << "Failed to initialize GLAD" << std::endl;
    return;
  }

  std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
}

Window::~Window() {
  if (m_Window) {
    glfwDestroyWindow(m_Window);
  }
  glfwTerminate();
}

bool Window::ShouldClose() const {
  return m_Window && glfwWindowShouldClose(m_Window);
}

void Window::Update() {
  glfwPollEvents();
  glfwSwapBuffers(m_Window);
}
