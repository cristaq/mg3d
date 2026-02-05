#pragma once
#include <string>

struct GLFWwindow;

class Window {
public:
  Window(int width, int height, const std::string &title);
  ~Window();

  bool ShouldClose() const;
  void Update();

  int GetWidth() const { return m_Width; }
  int GetHeight() const { return m_Height; }

  GLFWwindow *GetNativeWindow() const { return m_Window; }

private:
  GLFWwindow *m_Window;
  int m_Width;
  int m_Height;
  std::string m_Title;
};
