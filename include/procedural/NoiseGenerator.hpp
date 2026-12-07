#pragma once

// Interface de noise determinístico para texturas e animação.
// Value noise e FBM(Fractional Brownian Motion) tileáveis, determinísticos a partir de uma semente.
class NoiseGenerator {
public:
    explicit NoiseGenerator(unsigned int seed = 1u);

    // Valor em [0, 1) de uma célula inteira, com repetição periódica.
    float lattice(int x, int y, int periodX, int periodY) const;

    // Value noise contínuo em [0, 1).
    float valueNoise(float x, float y, int periodX, int periodY) const;

    // FBM tileável: u e v em [0, 1), períodos base por eixo.
    float tiledFbm(float u, float v, int periodX, int periodY, int octaves) const;

    // Ruído 1D (usado para oscilação de iluminação).
    float noise1D(float t) const;

private:
    unsigned int seed_;
};