#include "scene/Seats.hpp"

#include "procedural/MaterialGenerator.hpp"
#include "procedural/PrimitiveGenerator.hpp"

namespace Seats {

void addSeatModule(MeshData& mesh, float side, float zCenter, float length) {
    glm::vec3 leather(0.105f, 0.060f, 0.045f);
    glm::vec3 wornLeather(0.145f, 0.078f, 0.052f);
    const glm::vec3 seam(0.018f, 0.014f, 0.012f);
    const glm::vec3 frame(0.032f, 0.032f, 0.030f);

    if (zCenter < -2.0f) {
        leather *= 0.78f;
        wornLeather = glm::vec3(0.105f, 0.047f, 0.034f);
    } else if (zCenter > 2.0f) {
        wornLeather = glm::vec3(0.175f, 0.092f, 0.060f);
    }

    const float zStart = zCenter + length * 0.5f;
    const float zEnd = zCenter - length * 0.5f;

    // Estrutura inferior.
    mesh.appendBox({side * 1.35f, 0.16f, zCenter},
                   {0.78f, 0.30f, length - 0.08f}, frame, Materials::Metal);

    // Assento dividido em placas acolchoadas, mas mantendo formato quadrado.
    for (float zOffset : {-0.78f, 0.0f, 0.78f}) {
        mesh.appendBox({side * 1.38f, 0.43f, zCenter + zOffset},
                       {0.70f, 0.22f, 0.70f}, leather, Materials::Fabric);
        Primitives::appendCylinder(mesh,
                                   {side * 1.04f, 0.44f, zCenter + zOffset - 0.28f},
                                   {side * 1.04f, 0.44f, zCenter + zOffset + 0.28f},
                                   0.075f, 12, wornLeather, Materials::Fabric);

        // Costura fina entre cada lugar.
        mesh.appendBox({side * 1.735f, 0.54f, zCenter + zOffset},
                       {0.012f, 0.012f, 0.64f}, seam, Materials::Grime);
    }

    // Encosto inclinado em pequenos módulos separados.
    for (float zOffset : {-0.78f, 0.0f, 0.78f}) {
        mesh.appendBox({side * 1.70f, 1.03f, zCenter + zOffset},
                       {0.24f, 0.74f, 0.66f}, leather, Materials::Fabric);
        mesh.appendBox({side * 1.826f, 1.03f, zCenter + zOffset},
                       {0.012f, 0.66f, 0.018f}, seam, Materials::Grime);
    }

    // Linhas horizontais sutis nas costuras do encosto.
    for (float y : {0.72f, 1.04f, 1.36f}) {
        mesh.appendBox({side * 1.834f, y, zCenter},
                       {0.012f, 0.014f, length - 0.24f}, seam, Materials::Grime);
    }

    // Rasgos pequenos e manchas de umidade.
    mesh.appendBox({side * 1.842f, 0.78f, zCenter - 0.44f},
                   {0.012f, 0.14f, 0.08f}, wornLeather, Materials::Grime);
    mesh.appendBox({side * 1.842f, 1.23f, zCenter + 0.32f},
                   {0.012f, 0.09f, 0.05f}, seam, Materials::Grime);

    // Apoios metálicos nas extremidades.
    for (float z : {zStart - 0.05f, zEnd + 0.05f}) {
        mesh.appendBox({side * 1.48f, 0.64f, z},
                       {0.46f, 0.15f, 0.10f}, frame, Materials::Metal);
        mesh.appendBox({side * 1.82f, 0.58f, z},
                       {0.11f, 0.42f, 0.10f}, frame, Materials::Metal);
    }
}

void addBenches(MeshData& mesh) {
    constexpr float moduleLength = 2.40f;

    for (float side : {-1.0f, 1.0f}) {
        addSeatModule(mesh, side, 3.2f, moduleLength);
        addSeatModule(mesh, side, 0.2f, moduleLength);
        addSeatModule(mesh, side, -2.8f, moduleLength);
        addSeatModule(mesh, side, -5.8f, moduleLength);
        addSeatModule(mesh, side, -8.8f, moduleLength);
    }
}

// Monta módulos de bancos, costuras, encostos e estrutura metálica.

}