#version 330 core

in vec3 fragPos;
in vec3 fragNormal;
in vec2 fragTexCoord;

uniform vec3 objectColor;
uniform float roughness;
uniform vec3 lightPos;
uniform vec3 viewPos;

out vec4 FragColor;

void main() {
    // Нормализуем нормаль
    vec3 norm = normalize(fragNormal);
    
    // Вектор к источнику света
    vec3 lightDir = normalize(lightPos - fragPos);
    
    // Диффузное освещение
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * objectColor;
    
    // Окружающее освещение (ambient)
    vec3 ambient = 0.3 * objectColor;
    
    // Результирующий цвет
    vec3 result = ambient + diffuse;
    
    FragColor = vec4(result, 1.0);
}
