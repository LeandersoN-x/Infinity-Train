#include "effects/Lighting.hpp"
#include <cmath>
#include <utility>

Lighting::Lighting(std::vector<glm::vec3> positions)
    : positions_(std::move(positions)), noise_(11u) {
    if (positions_.size() > MaxLights) positions_.resize(MaxLights);
    colors_.assign(positions_.size(), glm::vec3(0.0f));
    update(0.0f, 0.5f);
}

// Calcula a oscilação das lâmpadas e envia posições e cores ao shader
void Lighting::update(float time, float tunnelGlow) {
    intensity_ = 0.72f + 0.38f * tunnelGlow;
    const glm::vec3 base(1.0f, 0.82f, 0.58f);

    for (std::size_t i = 0; i < colors_.size(); ++i) {
        const float slowNoise = noise_.noise1D(time * 0.65f + static_cast<float>(i) * 3.7f);
        const float electricalPulse = std::sin(time * 13.0f + static_cast<float>(i) * 2.1f);
        const float dropoutPhase = std::sin(time * 0.47f + static_cast<float>(i) * 1.73f);

        float flicker = std::max(0.48f, 0.80f + 0.18f * slowNoise + 0.08f * electricalPulse);
        if (dropoutPhase > 0.985f) {
            flicker *= 0.42f;
        } else if (dropoutPhase < -0.995f) {
            flicker *= 0.72f;
        }

        // Luzes distantes tornam-se progressivamente mais fracas
        // Uma das lâmpadas permanece quase apagada propositalmente
        const float deadLamp = (i == 4) ? 0.14f : 1.0f;
        const float guideLamp = (i == 2) ? 1.35f : 1.0f;
        const float distanceFalloff = 1.0f - static_cast<float>(i) * 0.018f;
        colors_[i] = base * (2.35f * intensity_ * flicker * distanceFalloff * deadLamp * guideLamp);
    }
}

void Lighting::apply(const Shader& shader) const {
    shader.setVec3Array("lightPos", positions_);
    shader.setVec3Array("lightColor", colors_);
    shader.setFloat("lightAttenuation", 0.22f);
    // Ambiente mínimo para manter silhuetas
    shader.setFloat("ambientLevel", 0.075f + 0.055f * intensity_);
}