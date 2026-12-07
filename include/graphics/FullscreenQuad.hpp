#pragma once

// VAO mínimo usado para executar passes GLSL sobre toda a tela.
class FullscreenQuad {
public:
    FullscreenQuad();
    ~FullscreenQuad();

    FullscreenQuad(const FullscreenQuad&) = delete;
    FullscreenQuad& operator=(const FullscreenQuad&) = delete;

    void draw() const;

private:
    unsigned int vao_ = 0;
};