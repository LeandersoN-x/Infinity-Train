#version 330 core

out vec2 vUV;

void main() {
    // Gera dois triângulos equivalentes a uma tela cheia sem enviar geometria por VBO.
    vec2 position = vec2(float(gl_VertexID & 1) * 2.0,
                         float((gl_VertexID >> 1) & 1) * 2.0);
    vUV = position;
    gl_Position = vec4(position * 2.0 - 1.0, 0.0, 1.0);
}