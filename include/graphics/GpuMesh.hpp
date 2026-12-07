#pragma once

#include <GL/glew.h>

#include "procedural/MeshGenerator.hpp"

// Interface da malha armazenada nos buffers OpenGL.
// Encapsula VAO, VBO e EBO de uma malha. Os buffers são liberados no destrutor.
class GpuMesh {
public:
    GpuMesh() = default;
    ~GpuMesh();

    GpuMesh(const GpuMesh&) = delete;
    GpuMesh& operator=(const GpuMesh&) = delete;

    void upload(const MeshData& mesh);
    void draw() const;
    bool empty() const { return indexCount_ == 0; }

private:
    unsigned int vao_ = 0;
    unsigned int vbo_ = 0;
    unsigned int ebo_ = 0;
    GLsizei indexCount_ = 0;

    void release();
};