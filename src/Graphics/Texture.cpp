#include "Texture.h"
#include <glad/glad.h>
#define STB_IMAGE_IMPLEMENTATION
#include <iostream>
#include <stb_image.h>

Texture::Texture(const std::string &path)
    : m_RendererID(0), m_FilePath(path), m_LocalBuffer(nullptr), m_Width(0),
      m_Height(0), m_BPP(0) {
  stbi_set_flip_vertically_on_load(1);
  m_LocalBuffer = stbi_load(path.c_str(), &m_Width, &m_Height, &m_BPP,
                            4); // load 4 channels to RAM

  if (!m_LocalBuffer) {
    std::cerr << "Failed to load texture: " << path << std::endl;
    std::cerr << "Reason: " << stbi_failure_reason() << std::endl;
    return;
  }

  glGenTextures(1, &m_RendererID);            // GPU creates a texture ID
  glBindTexture(GL_TEXTURE_2D, m_RendererID); // Make it active

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_Width, m_Height, 0, GL_RGBA,
               GL_UNSIGNED_BYTE, m_LocalBuffer); // place in VRAM
  glBindTexture(GL_TEXTURE_2D, 0);               // unbind texture

  if (m_LocalBuffer)
    stbi_image_free(m_LocalBuffer); // free RAM
}

Texture::~Texture() { glDeleteTextures(1, &m_RendererID); }

void Texture::Bind(unsigned int slot) const {
  glActiveTexture(GL_TEXTURE0 + slot);        // activate texture unit
  glBindTexture(GL_TEXTURE_2D, m_RendererID); // bind texture to texture unit
}

void Texture::Unbind() const { glBindTexture(GL_TEXTURE_2D, 0); }
