#include "Shader.h"
#include <fstream>
#include <glad/glad.h>
#include <iostream>
#include <sstream>
#include <vector>

// Helper function to read file contents
static std::string ReadFile(const std::string &filepath) {
  std::ifstream file(filepath);
  if (!file.is_open()) {
    std::cerr << "Failed to open shader file: " << filepath << std::endl;
    return "";
  }

  std::stringstream buffer;
  buffer << file.rdbuf();
  return buffer.str();
}

Shader::Shader(const std::string &vertexPath, const std::string &fragmentPath) {
  // Read shader source code from files
  std::string vertexSource = ReadFile(vertexPath);
  std::string fragmentSource = ReadFile(fragmentPath);

  if (vertexSource.empty() || fragmentSource.empty()) {
    std::cerr << "Shader source is empty! Check file paths." << std::endl;
    m_RendererID = 0;
    return;
  }

  unsigned int vs = CompileShader(GL_VERTEX_SHADER, vertexSource);
  unsigned int fs = CompileShader(GL_FRAGMENT_SHADER, fragmentSource);

  m_RendererID = glCreateProgram();
  glAttachShader(m_RendererID, vs);
  glAttachShader(m_RendererID, fs);
  glLinkProgram(m_RendererID);

  int isLinked = 0;
  glGetProgramiv(m_RendererID, GL_LINK_STATUS, &isLinked);
  if (isLinked == GL_FALSE) {
    int maxLength = 0;
    glGetProgramiv(m_RendererID, GL_INFO_LOG_LENGTH, &maxLength);
    std::vector<char> infoLog(maxLength);
    glGetProgramInfoLog(m_RendererID, maxLength, &maxLength, &infoLog[0]);
    std::cerr << "Shader Link failure: " << infoLog.data() << std::endl;

    glDeleteProgram(m_RendererID);
    glDeleteShader(vs);
    glDeleteShader(fs);
    return;
  }

  glDeleteShader(vs);
  glDeleteShader(fs);
}

Shader::~Shader() { glDeleteProgram(m_RendererID); }

void Shader::Bind() const { glUseProgram(m_RendererID); }

void Shader::Unbind() const { glUseProgram(0); }

unsigned int Shader::CompileShader(unsigned int type,
                                   const std::string &source) {
  unsigned int id = glCreateShader(type);
  const char *src = source.c_str();
  glShaderSource(id, 1, &src, nullptr);
  glCompileShader(id);

  int result;
  glGetShaderiv(id, GL_COMPILE_STATUS, &result);
  if (result == GL_FALSE) {
    int length;
    glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
    std::vector<char> message(length);
    glGetShaderInfoLog(id, length, &length, &message[0]);
    std::cerr << "Failed to compile "
              << (type == GL_VERTEX_SHADER ? "vertex" : "fragment")
              << " shader!" << std::endl;
    std::cerr << message.data() << std::endl;
    glDeleteShader(id);
    return 0;
  }

  return id;
}

int Shader::GetUniformLocation(const std::string &name) const {
  return glGetUniformLocation(m_RendererID, name.c_str());
}

void Shader::SetUniform1i(const std::string &name, int value) {
  glUniform1i(GetUniformLocation(name), value);
}

void Shader::SetUniform1f(const std::string &name, float value) {
  glUniform1f(GetUniformLocation(name), value);
}

void Shader::SetUniform3f(const std::string &name, float v1, float v2,
                          float v3) {
  glUniform3f(GetUniformLocation(name), v1, v2, v3);
}

void Shader::SetUniform4f(const std::string &name, float v1, float v2, float v3,
                          float v4) {
  glUniform4f(GetUniformLocation(name), v1, v2, v3, v4);
}
