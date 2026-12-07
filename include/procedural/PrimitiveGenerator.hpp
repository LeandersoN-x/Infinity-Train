#pragma once

#include <glm/vec3.hpp>

#include <vector>

#include "procedural/MeshGenerator.hpp"

namespace Primitives {

// Cilindro sem tampas entre start e end (barras, cabos, tubulações).
void appendCylinder(MeshData& mesh,
                    const glm::vec3& start,
                    const glm::vec3& end,
                    float radius,
                    int segments,
                    const glm::vec3& color,
                    int material);

// Fita curva gerada como uma faixa 3D achatada ao longo de uma curva.
// width controla a largura da fita e thickness a espessura lateral.
void appendCurvedStrap(MeshData& mesh,
                       const std::vector<glm::vec3>& points,
                       float width,
                       float thickness,
                       const glm::vec3& color,
                       int material);

// Elipsoide suave, útil para almofadas, braços arredondados e detalhes orgânicos.
void appendEllipsoid(MeshData& mesh,
                     const glm::vec3& center,
                     const glm::vec3& radii,
                     int segments,
                     int rings,
                     const glm::vec3& color,
                     int material);
}