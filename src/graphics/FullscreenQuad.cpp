#include "graphics/FullscreenQuad.hpp"

#include <GL/glew.h>

FullscreenQuad::FullscreenQuad() {
    glGenVertexArrays(1, &vao_);
}

FullscreenQuad::~FullscreenQuad() {
    if (vao_) {
        glDeleteVertexArrays(1, &vao_);
    }
}

// Renderiza um triângulo que cobre toda a tela para passes de shader
void FullscreenQuad::draw() const {
    glBindVertexArray(vao_);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
}