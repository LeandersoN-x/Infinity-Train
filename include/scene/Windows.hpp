#pragma once

#include "procedural/MeshGenerator.hpp"

namespace Windows {

// Paredes laterais com molduras, montantes, peitoris e vidros.
// Os vidros vão para 'glass', que é desenhada com transparência.
void addSideWalls(MeshData& opaque, MeshData& glass);

}