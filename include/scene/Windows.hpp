#pragma once

#include "procedural/MeshGenerator.hpp"

namespace Windows {

// Interface das paredes laterais e superfícies de vidro.
void addSideWalls(MeshData& opaque, MeshData& glass);

}