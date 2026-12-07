#pragma once

#include "graphics/GpuMesh.hpp"
#include "graphics/Renderer.hpp"
#include "procedural/MeshGenerator.hpp"

// Interface do túnel externo repetido e animado.
class Tunnel {
public:
    static constexpr int SegmentCount = 6;
    static constexpr float SegmentLength = 8.0f;
    static constexpr float Speed = 10.0f;

    Tunnel() = default;

    void build();
    void update(float deltaTime);
    void draw(Renderer& renderer) const;

    // Pulso [0, 1] conforme as luminárias do túnel passam pelas janelas.
    float glow() const;

private:
    float offset_ = 0.0f;
    GpuMesh segment_;

    static void appendSegment(MeshData& mesh);
};