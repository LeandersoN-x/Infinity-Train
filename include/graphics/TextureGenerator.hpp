#pragma once

#include <cstddef>
#include <vector>

namespace TextureGenerator {

// Interface da imagem procedural usada como atlas de materiais.
struct TextureImage {
    int width = 0;
    int height = 0;
    std::vector<unsigned char> pixels; // RGBA8, linhas de cima para baixo
};

// Gera em memória o atlas com todos os materiais (4 colunas x 3 linhas de 256 px).
TextureImage createMaterialAtlas(unsigned int seed = 1337u);

}