#pragma once

#include <vector>

#include <glm/vec3.hpp>

#include "graphics/GpuMesh.hpp"
#include "procedural/MeshGenerator.hpp"

// Interface do modelo completo do vagão e suas malhas separadas.
class Train {
public:
    Train() = default;
    ~Train() = default;

    Train(const Train&) = delete;
    Train& operator=(const Train&) = delete;

    void build();

    const GpuMesh& opaqueMesh() const { return opaqueGpu_; }
    const GpuMesh& glassMesh() const { return glassGpu_; }

    // Posições das luminárias do teto, usadas pela iluminação.
    std::vector<glm::vec3> ceilingLights() const;

private:
    MeshData opaque_;
    MeshData glass_;
    GpuMesh opaqueGpu_;
    GpuMesh glassGpu_;

    void addInterior();
    void addCeiling();
    void addPillars();
};