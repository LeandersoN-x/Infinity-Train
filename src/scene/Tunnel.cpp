#include "scene/Tunnel.hpp"

#include <cmath>

#include <glm/gtc/matrix_transform.hpp>

#include "procedural/MaterialGenerator.hpp"
#include "procedural/PrimitiveGenerator.hpp"

namespace {
constexpr float Pi2 = 6.28318530718f;
constexpr float TotalLength = Tunnel::SegmentCount * Tunnel::SegmentLength;
}

void Tunnel::build() {
    MeshData mesh;
    appendSegment(mesh);
    segment_.upload(mesh);
}

void Tunnel::update(float deltaTime) {
    offset_ = std::fmod(offset_ + Speed * deltaTime, TotalLength);
}

float Tunnel::glow() const {
    const float wave = 0.5f + 0.5f * std::sin(offset_ * Pi2 / SegmentLength);
    return wave * wave;
}

void Tunnel::draw(Renderer& renderer) const {
    for (int i = 0; i < SegmentCount; ++i) {
        const float pos = std::fmod(offset_ + static_cast<float>(i) * SegmentLength, TotalLength);

        const float z = -16.0f + pos - SegmentLength;
        if (z > 12.0f || z + SegmentLength < -12.0f) {
            continue;
        }

        renderer.drawOpaque(segment_, glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, z)));
    }
}

void Tunnel::appendSegment(MeshData& mesh) {
    constexpr float L = SegmentLength;

    // Fundo do túnel quase invisível (era 0.07 / 0.06 / 0.05)
    mesh.appendBox({0.0f, -0.55f, L * 0.5f}, {9.0f, 0.5f, L}, glm::vec3(0.01f), Materials::Concrete);
    for (float side : {-1.0f, 1.0f}) {
        mesh.appendBox({side * 4.6f, 2.0f, L * 0.5f}, {0.6f, 4.4f, L}, glm::vec3(0.01f), Materials::Concrete);
    }
    mesh.appendBox({0.0f, 4.7f, L * 0.5f}, {9.0f, 0.6f, L}, glm::vec3(0.01f), Materials::Concrete);
    // Pilares enferrujados
    for (float z : {0.5f, 4.5f}) {
        for (float side : {-1.0f, 1.0f}) {
            mesh.appendBox({side * 2.75f, 2.0f, z}, {0.36f, 4.4f, 0.46f},
                           glm::vec3(0.20f, 0.15f, 0.10f), Materials::Rust);
        }
    }

    // Viga
    mesh.appendBox({0.0f, 4.25f, 2.5f}, {5.5f, 0.3f, 0.4f}, glm::vec3(0.08f), Materials::Metal);

    // Cabos e tubulações
    for (float x : {-2.2f, -3.2f, 2.2f, 3.2f}) {
        Primitives::appendCylinder(mesh, glm::vec3(x, 4.05f, 0.0f), glm::vec3(x, 4.05f, L),
                                   0.05f, 6, glm::vec3(0.04f), Materials::Rubber);
    }
    for (float side : {-1.0f, 1.0f}) {
        Primitives::appendCylinder(mesh, glm::vec3(side * 3.85f, 0.6f, 0.0f),
                                   glm::vec3(side * 3.85f, 0.6f, L),
                                   0.16f, 8, glm::vec3(0.10f), Materials::Metal);
    }

    // Luminária emissiva do túnel — luz amarelada fraca
    mesh.appendBox({0.0f, 4.36f, L * 0.5f}, {1.2f, 0.08f, 0.6f},
                   glm::vec3(0.85f, 0.65f, 0.30f), Materials::Emissive);
}