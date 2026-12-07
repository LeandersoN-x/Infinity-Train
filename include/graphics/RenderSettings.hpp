#pragma once

#include <glm/vec3.hpp>

struct RenderSettings {
    float renderScale = 1.0f;
    float nearPlane = 0.1f;
    float farPlane = 100.0f;

    float fogDensity = 0.16f;
    float fogStart = 2.40f;

    glm::vec3 fogColor{0.025f, 0.032f, 0.028f};

    float grainStrength = 0.038f;
    float vignetteStrength = 0.62f;
    float saturation = 0.36f;

    glm::vec3 gradeTint{0.88f, 0.82f, 0.70f};
    float gradeStrength = 0.42f;
    float ditherLevels = 32.0f;
};

// Valores que controlam resolução interna, neblina e color grading.