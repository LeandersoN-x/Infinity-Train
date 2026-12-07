#pragma once

#include <glm/vec2.hpp>

#include "graphics/FullscreenQuad.hpp"
#include "graphics/RenderSettings.hpp"
#include "graphics/Shader.hpp"

// Granulação, vinheta, color grading, saturação e dithering ordenado.
class PostProcessing {
public:
    PostProcessing();

    void apply(const FullscreenQuad& quad,
               unsigned int source,
               float time,
               const glm::vec2& resolution,
               const RenderSettings& settings);

private:
    Shader shader_;
};