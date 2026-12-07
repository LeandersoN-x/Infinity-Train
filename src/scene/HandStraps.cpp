#include "scene/HandStraps.hpp"

#include "procedural/MaterialGenerator.hpp"
#include "procedural/PrimitiveGenerator.hpp"

#include <cmath>
#include <vector>

namespace HandStraps {

void addRailsAndStraps(MeshData& mesh) {
    const glm::vec3 metal(0.13f, 0.13f, 0.12f);
    const glm::vec3 strapColor(0.66f, 0.65f, 0.62f);

    constexpr float kTwoPi = 6.28318530718f;

    for (float side : {-1.0f, 1.0f}) {
        const float x = side * 1.35f;

        Primitives::appendCylinder(mesh,
                                   glm::vec3(x, 3.03f, 4.45f),
                                   glm::vec3(x, 3.03f, -9.45f),
                                   0.022f, 10, metal,
                                   Materials::ChromeRail);

        for (float z = 3.55f; z >= -8.75f; z -= 1.35f) {
            Primitives::appendCylinder(mesh,
                                       glm::vec3(x, 2.94f, z),
                                       glm::vec3(x, 3.04f, z),
                                       0.032f, 8, metal,
                                       Materials::Metal);

            // Pequeno círculo de fita, pendurado diretamente no trilho.
            // Altura e largura próximas a 20 cm no modelo da cena.
            constexpr int segments = 36;
            std::vector<glm::vec3> points;
            points.reserve(static_cast<std::size_t>(segments));

            for (int i = 0; i < segments; ++i) {
                const float t = static_cast<float>(i) /
                                static_cast<float>(segments);
                const float angle = kTwoPi * t;

                const float zOffset = 0.105f * std::cos(angle);
                const float y = 2.78f - 0.105f * std::sin(angle);

                points.emplace_back(x, y, z + zOffset);
            }

            Primitives::appendCurvedStrap(mesh, points,
                                          0.035f, 0.018f,
                                          strapColor, Materials::Fabric);

            // Gargalo curto que liga o círculo ao presilha no teto.
            Primitives::appendCylinder(mesh,
                                       glm::vec3(x, 2.87f, z),
                                       glm::vec3(x, 2.94f, z),
                                       0.018f, 8, strapColor,
                                       Materials::Rubber);
        }
    }
}

}