#include "scene/Windows.hpp"

#include "procedural/MaterialGenerator.hpp"
#include "procedural/PrimitiveGenerator.hpp"

namespace Windows {
namespace {

void addSideWall(MeshData& opaque, MeshData& glass, float x) {
    const glm::vec3 wallColor(0.055f, 0.055f, 0.050f);
    const glm::vec3 lowerColor(0.025f, 0.025f, 0.023f);
    const glm::vec3 frameColor(0.018f, 0.018f, 0.017f);
    const glm::vec3 glassColor(0.012f, 0.018f, 0.018f);

    opaque.appendBox({x, 0.55f, -2.5f}, {0.16f, 1.10f, 15.0f}, lowerColor, Materials::Metal);
    opaque.appendBox({x, 2.90f, -2.5f}, {0.16f, 0.60f, 15.0f}, wallColor, Materials::WallPaint);

    // Painel lateral sem divisões vazadas, mais próximo do vagão da referência.
    glass.appendBox({x, 1.825f, -2.5f}, {0.025f, 1.25f, 14.35f}, glassColor, Materials::Glass);

    // Estruturas finas apenas nas extremidades dos painéis e no limite do vagão.
    for (float z : {4.05f, -9.05f}) {
        opaque.appendBox({x, 1.82f, z}, {0.055f, 1.55f, 0.075f}, frameColor, Materials::Metal);
    }

    // Gotas, riscos e marcas secas distribuídas sobre o vidro.
    const float sideInset = x > 0.0f ? x - 0.018f : x + 0.018f;
    for (int i = 0; i < 9; ++i) {
        const float z = 3.55f - i * 1.48f;
        const float y = 1.25f + static_cast<float>((i * 37) % 9) * 0.055f;
        opaque.appendBox({sideInset, y, z},
                         {0.008f, 0.035f + (i % 3) * 0.018f, 0.006f},
                         glm::vec3(0.025f, 0.028f, 0.027f), Materials::Grime);
    }

    // Rachaduras ramificadas e respingos assimétricos em dois painéis distantes.
    for (float z : {-3.6f, -7.2f}) {
        opaque.appendBox({sideInset, 1.88f, z},
                         {0.010f, 0.006f, 0.30f},
                         frameColor, Materials::Metal);
        opaque.appendBox({sideInset, 1.88f, z - 0.10f},
                         {0.010f, 0.006f, 0.12f},
                         frameColor, Materials::Metal);
    }

    for (float z : {-5.1f, -8.1f}) {
        opaque.appendBox({sideInset, 1.72f, z},
                         {0.008f, 0.006f, 0.14f}, frameColor, Materials::Metal);
        opaque.appendBox({sideInset, 1.72f, z + 0.08f},
                         {0.008f, 0.006f, 0.09f}, frameColor, Materials::Metal);
    }
}
}

void addSideWalls(MeshData& opaque, MeshData& glass) {
    addSideWall(opaque, glass, -2.02f);
    addSideWall(opaque, glass, 2.02f);
}

}