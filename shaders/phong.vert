#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;

// Outputs to fragment shader
out vec3 FragPos;      // Fragment position in world space
out vec3 Normal;       // Normal in world space
out vec2 TexCoords;    // Texture coordinates

// Transformation matrices
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    // Transform position to world space
    FragPos = vec3(model * vec4(aPos, 1.0));
    
    // Transform normal to world space (use normal matrix to handle non-uniform scaling)
    Normal = mat3(transpose(inverse(model))) * aNormal;
    
    // Pass texture coordinates
    TexCoords = aTexCoords;
    
    // Final position in clip space
    gl_Position = projection * view * vec4(FragPos, 1.0);
}
