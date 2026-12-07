#pragma once

#include <cstddef>
#include <vector>

#include <glm/vec3.hpp>

#include "graphics/Shader.hpp"
#include "procedural/NoiseGenerator.hpp"

// Luzes de teto com oscilação e intensidade modulada pelas regiões do túnel.
class Lighting {
public:
    static constexpr std::size_t MaxLights = 6;

    explicit Lighting(std::vector<glm::vec3> positions);

    // tunnelGlow em [0, 1]: quanto o túnel iluminado está passando pelas janelas.
    void update(float time, float tunnelGlow);
    void apply(const Shader& shader) const;

private:
    std::vector<glm::vec3> positions_;
    std::vector<glm::vec3> colors_;
    NoiseGenerator noise_;
    float intensity_ = 0.8f;
};