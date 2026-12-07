#include "scene/Train.hpp"

#include "procedural/MaterialGenerator.hpp"
#include "procedural/PrimitiveGenerator.hpp"
#include "scene/HandStraps.hpp"
#include "scene/Seats.hpp"
#include "scene/Windows.hpp"

namespace {
constexpr float LightZ[] = {4.1f, 1.5f, -1.1f, -3.7f, -6.3f, -8.9f};
constexpr float PillarZ[] = {2.1f, -0.9f, -3.9f, -6.9f};
}

void Train::build() {
    opaque_.vertices.clear();
    opaque_.indices.clear();
    glass_.vertices.clear();
    glass_.indices.clear();

    addInterior();

    opaqueGpu_.upload(opaque_);
    glassGpu_.upload(glass_);
}

std::vector<glm::vec3> Train::ceilingLights() const {
    std::vector<glm::vec3> lights;
    for (float z : LightZ) {
        lights.emplace_back(0.0f, 2.95f, z);
    }
    return lights;
}

void Train::addInterior() {
    const glm::vec3 floorColor(0.045f, 0.045f, 0.040f);
    const glm::vec3 ceilingColor(0.018f, 0.018f, 0.017f);
    const glm::vec3 wallColor(0.055f, 0.055f, 0.050f);
    
    // Piso e Teto
    opaque_.appendBox({0.0f, -0.12f, -2.5f},  {4.15f, 0.24f, 15.2f}, floorColor,   Materials::Floor);
    opaque_.appendBox({0.0f,  3.25f, -2.5f},  {4.15f, 0.22f, 15.2f}, ceilingColor, Materials::Ceiling);
    
    // Parede da frente (atrás da câmera)
    opaque_.appendBox({0.0f,  1.60f,  5.05f}, {4.15f, 3.2f, 0.18f},  wallColor, Materials::WallPaint);

    // Parede do fundo (o fundo é escuro, a neblina vai cobrir)
    opaque_.appendBox({0.0f,  1.60f, -10.05f}, {4.15f, 3.2f, 0.18f},  wallColor, Materials::WallPaint);

    Windows::addSideWalls(opaque_, glass_);
    Seats::addBenches(opaque_);
    HandStraps::addRailsAndStraps(opaque_);
    addPillars();
    addCeiling();

    const glm::vec3 grime(0.025f, 0.024f, 0.020f);
    const glm::vec3 rust(0.12f, 0.055f, 0.025f);

    // Marcas de água e sujeira que quebram superfícies perfeitamente limpas.
    for (float z : {-8.2f, -5.2f, -2.2f, 0.8f, 3.8f}) {
        opaque_.appendBox({-1.96f, 1.55f, z}, {0.012f, 0.75f, 0.035f}, grime, Materials::Grime);
        opaque_.appendBox({ 1.96f, 1.55f, z}, {0.012f, 0.75f, 0.035f}, grime, Materials::Grime);
    }

    // Ferrugem leve ao redor dos montantes inferiores e no piso.
    for (float z : {-7.0f, -4.0f, -1.0f, 2.0f}) {
        opaque_.appendBox({-1.82f, 0.10f, z}, {0.10f, 0.18f, 0.18f}, rust, Materials::Rust);
        opaque_.appendBox({ 1.82f, 0.10f, z}, {0.10f, 0.18f, 0.18f}, rust, Materials::Rust);
    }

    // Manchas irregulares no piso central, próximas ao eixo do corredor.
    opaque_.appendBox({-0.55f, 0.015f, -4.8f}, {0.28f, 0.008f, 0.75f}, grime, Materials::Grime);
    opaque_.appendBox({ 0.42f, 0.015f, -1.6f}, {0.18f, 0.008f, 1.05f}, grime, Materials::Grime);

    // Painéis e ranhuras no piso: quebram a superfície excessivamente lisa.
    for (float x : {-1.15f, -0.38f, 0.38f, 1.15f}) {
        opaque_.appendBox({x, 0.018f, -2.5f},
                          {0.018f, 0.008f, 14.8f}, grime, Materials::Grime);
    }
    for (float z : {3.8f, 1.0f, -1.8f, -4.6f, -7.4f}) {
        opaque_.appendBox({0.0f, 0.020f, z},
                          {3.85f, 0.010f, 0.018f}, grime, Materials::Grime);
    }

    // Descascamento irregular nas paredes laterais.
    for (float z : {-7.9f, -4.9f, -1.9f, 1.1f, 3.8f}) {
        opaque_.appendBox({-1.94f, 2.12f, z},
                          {0.015f, 0.42f, 0.20f}, grime, Materials::Grime);
        opaque_.appendBox({ 1.94f, 2.12f, z + 0.28f},
                          {0.015f, 0.30f, 0.16f}, grime, Materials::Grime);
    }

    // Porta escurecida no fundo e sinalização de emergência quase apagada.
    const glm::vec3 door(0.018f, 0.018f, 0.017f);
    opaque_.appendBox({0.0f, 1.38f, -9.93f}, {1.05f, 2.36f, 0.025f}, door, Materials::Metal);
    opaque_.appendBox({0.0f, 1.38f, -9.905f}, {0.82f, 2.08f, 0.018f}, door, Materials::Grime);
    opaque_.appendBox({0.38f, 1.38f, -9.88f}, {0.055f, 0.12f, 0.025f}, rust, Materials::Rust);
    opaque_.appendBox({0.0f, 2.82f, -9.87f}, {0.38f, 0.10f, 0.020f},
                      glm::vec3(0.42f, 0.12f, 0.08f), Materials::Emissive);

    for (float x : {-0.12f, 0.12f}) {
        opaque_.appendBox({x, 1.28f, -9.84f}, {0.052f, 0.34f, 0.035f}, rust, Materials::Metal);
        opaque_.appendBox({x, 1.08f, -9.82f}, {0.050f, 0.055f, 0.050f}, rust, Materials::Rust);
    }

    opaque_.appendBox({0.0f, 2.82f, -9.87f}, {0.38f, 0.10f, 0.020f},
                      glm::vec3(0.52f, 0.105f, 0.08f), Materials::Emissive);

    opaque_.appendBox({-1.93f, 2.48f, 4.25f}, {0.016f, 0.26f, 0.58f},
                      glm::vec3(0.20f, 0.16f, 0.10f), Materials::WallPaint);
    opaque_.appendBox({ 1.93f, 2.48f, 4.25f}, {0.016f, 0.26f, 0.58f},
                      glm::vec3(0.20f, 0.16f, 0.10f), Materials::WallPaint);

    opaque_.appendBox({-0.50f, 0.04f, -5.80f}, {0.32f, 0.04f, 0.18f},
                      glm::vec3(0.055f, 0.060f, 0.052f), Materials::Rubber);
    opaque_.appendBox({0.82f, 0.05f, -3.20f}, {0.38f, 0.05f, 0.10f},
                      glm::vec3(0.10f, 0.08f, 0.05f), Materials::WallPaint);

    Primitives::appendCylinder(opaque_,
                               glm::vec3(-0.72f, 0.02f, -7.05f),
                               glm::vec3(-0.72f, 0.26f, -7.05f),
                               0.045f, 8, glm::vec3(0.08f, 0.07f, 0.06f),
                               Materials::Rubber);

    opaque_.appendBox({-1.91f, 1.48f, 2.15f}, {0.10f, 0.34f, 0.26f},
                      glm::vec3(0.16f, 0.055f, 0.035f), Materials::Rust);
    opaque_.appendBox({-1.84f, 1.48f, 2.15f}, {0.025f, 0.12f, 0.08f},
                      glm::vec3(0.18f, 0.16f, 0.10f), Materials::Metal);
}

void Train::addPillars() {
    const glm::vec3 paint(0.22f, 0.22f, 0.20f);

    for (float z : PillarZ) {
        for (float side : {-1.0f, 1.0f}) {
            Primitives::appendCylinder(opaque_,
                                       glm::vec3(side * 1.85f, -0.02f, z),
                                       glm::vec3(side * 1.85f, 3.14f, z),
                                       0.065f, 10, paint, Materials::Metal);
        }
    }

    const glm::vec3 rust(0.12f, 0.055f, 0.025f);

    // Ferrugem leve nos pilares.
    for (float z : {-3.9f, -6.9f}) {
        opaque_.appendBox({-1.85f, 0.10f, z}, {0.10f, 0.18f, 0.18f}, rust, Materials::Rust);
        opaque_.appendBox({ 1.85f, 0.10f, z}, {0.10f, 0.18f, 0.18f}, rust, Materials::Rust);
    }

    const glm::vec3 grime(0.025f, 0.024f, 0.020f);

    // Manchas de sujeira nos pilares.
    for (float z : {-3.9f, -6.9f}) {
        opaque_.appendBox({-1.85f, 0.10f, z}, {0.10f, 0.18f, 0.18f}, grime, Materials::Grime);
        opaque_.appendBox({ 1.85f, 0.10f, z}, {0.10f, 0.18f, 0.18f}, grime, Materials::Grime);
    }
}

void Train::addCeiling() {
    const glm::vec3 beamColor(0.04f, 0.04f, 0.038f);
    const glm::vec3 lampColor(0.85f, 0.65f, 0.35f);

    // Vigas transversais discretas (substituindo as antigas que faziam o "quadro")
    for (float z : {2.8f, 0.2f, -2.4f, -5.0f, -7.6f}) {
        opaque_.appendBox({0.0f, 3.16f, z}, {3.75f, 0.04f, 0.06f}, beamColor, Materials::Metal);
    }

    // Longarinas laterais no teto
    for (float x : {-1.4f, 1.4f}) {
        opaque_.appendBox({x, 3.16f, -2.5f}, {0.08f, 0.04f, 15.0f}, beamColor, Materials::Metal);
    }

    // Luminárias (lâmpadas)
    for (float z : LightZ) {
        opaque_.appendBox({0.0f, 3.14f, z}, {0.55f, 0.04f, 0.9f}, lampColor, Materials::Emissive);
    }

    const glm::vec3 stain(0.018f, 0.018f, 0.015f);
    for (float z : {3.8f, 0.8f, -2.5f, -5.8f}) {
        opaque_.appendBox({0.0f, 3.235f, z}, {0.50f, 0.008f, 0.32f}, stain, Materials::Grime);
        opaque_.appendBox({0.0f, 3.24f, z - 0.18f}, {0.09f, 0.006f, 0.52f}, stain, Materials::Grime);
    }

    const glm::vec3 deadLamp(0.09f, 0.08f, 0.06f);
    opaque_.appendBox({0.0f, 3.14f, -6.3f}, {0.55f, 0.04f, 0.9f}, deadLamp, Materials::Emissive);
}