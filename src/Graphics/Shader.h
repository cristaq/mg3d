#pragma once

#include <string>

class Shader {
public:
  // Constructor now takes FILE PATHS instead of source code
  Shader(const std::string &vertexPath, const std::string &fragmentPath);
  ~Shader();

  void Bind() const;
  void Unbind() const;

  int GetUniformLocation(const std::string &name) const;

  // Uniform setters
  void SetUniform1i(const std::string &name, int value);
  void SetUniform1f(const std::string &name, float value);
  void SetUniform3f(const std::string &name, float v1, float v2, float v3);
  void SetUniform4f(const std::string &name, float v1, float v2, float v3,
                    float v4);

private:
  unsigned int m_RendererID;

  unsigned int CompileShader(unsigned int type, const std::string &source);
};
