#version 330 core
out vec4 FragColor;

// Inputs from vertex shader
in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

// Material properties
struct Material {
    sampler2D diffuse;    // Diffuse texture
    vec3 specular;        // Specular color
    float shininess;      // Shininess factor
};

// Light properties
struct Light {
    vec3 position;        // Light position in world space
    
    vec3 ambient;         // Ambient light color
    vec3 diffuse;         // Diffuse light color
    vec3 specular;        // Specular light color
};

uniform Material material;
uniform Light light;
uniform vec3 viewPos;     // Camera position

void main() {
    // Normalize the normal vector (interpolation can change its length)
    vec3 norm = normalize(Normal);
    
    // Direction from fragment to light source
    vec3 lightDir = normalize(light.position - FragPos);
    
    // Direction from fragment to camera
    vec3 viewDir = normalize(viewPos - FragPos);
    
    // Reflection direction
    vec3 reflectDir = reflect(-lightDir, norm);
    
    // --- AMBIENT LIGHTING ---
    vec3 ambient = light.ambient * texture(material.diffuse, TexCoords).rgb;
    
    // --- DIFFUSE LIGHTING ---
    // Calculate diffuse impact based on angle between normal and light
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = light.diffuse * diff * texture(material.diffuse, TexCoords).rgb;
    
    // --- SPECULAR LIGHTING ---
    // Calculate specular impact based on reflection
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 specular = light.specular * spec * material.specular;
    
    // --- FINAL COLOR ---
    vec3 result = ambient + diffuse + specular;
    FragColor = vec4(result, 1.0);
}
