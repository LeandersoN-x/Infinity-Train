#version 330 core

// Transforma vértices para mundo, câmera e tela; encaminha atributos ao fragment shader.

layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec3 aColor;
layout (location = 3) in vec2 aUV;
layout (location = 4) in float aMaterial;

out vec3 vPosition;
out vec3 vNormal;
out vec3 vColor;
out vec2 vUV;
out float vMaterial;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    vec4 world = model * vec4(aPosition, 1.0);
    vPosition = world.xyz;
    vNormal = mat3(model) * aNormal;
    vColor = aColor;
    vUV = aUV;
    vMaterial = aMaterial;

    gl_Position = projection * view * world;
}