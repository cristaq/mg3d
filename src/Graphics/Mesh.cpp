#include "Mesh.h"
#include <cstddef>
#include <glad/glad.h>
#include <string>

Mesh::Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices,
           std::vector<std::shared_ptr<Texture>> textures) {
  this->vertices = vertices;
  this->indices = indices;
  this->textures = textures;

  setupMesh();
}

void Mesh::Draw(Shader &shader) {
  // Bind shader first
  shader.Bind();

  // Bind textures and set shader uniforms
  for (unsigned int i = 0; i < textures.size(); i++) {
    glActiveTexture(GL_TEXTURE0 + i);

    // Set the shader uniform for this texture
    std::string uniformName = "texture" + std::to_string(i + 1);
    int texLocation = shader.GetUniformLocation(uniformName);
    if (texLocation != -1) {
      glUniform1i(texLocation, i);
    }

    // Bind the actual texture
    if (textures[i]) {
      textures[i]->Bind(i);
    }
  }

  // Draw mesh
  glBindVertexArray(VAO);
  glDrawElements(GL_TRIANGLES, static_cast<unsigned int>(indices.size()),
                 GL_UNSIGNED_INT, 0);
  glBindVertexArray(0);

  // Reset to default texture unit
  glActiveTexture(GL_TEXTURE0);
}

void Mesh::setupMesh() {
  glGenVertexArrays(1, &VAO); // create VAO
  glGenBuffers(1, &VBO);      // create VBO
  glGenBuffers(1, &EBO);      // create EBO

  glBindVertexArray(VAO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO); // bind VBO

  glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), &vertices[0],
               GL_STATIC_DRAW); // copy vertices to VBO

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO); // bind EBO
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int),
               &indices[0], GL_STATIC_DRAW); // copy indices to EBO

  // Vertex Positions
  glEnableVertexAttribArray(0); // enable vertex positions
  glVertexAttribPointer(
      0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
      (void *)0); // tell OpenGL how to interpret the vertex data

  // Vertex Normals
  glEnableVertexAttribArray(1); // enable vertex normals
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                        (void *)offsetof(Vertex, Normal));

  // Vertex Texture Coords
  glEnableVertexAttribArray(2); // enable vertex texture coords
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                        (void *)offsetof(Vertex, TexCoords));

  glBindVertexArray(0); // unbind VAO
}
