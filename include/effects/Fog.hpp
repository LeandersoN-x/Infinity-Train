#pragma once

#include "graphics/FullscreenQuad.hpp"
#include "graphics/RenderSettings.hpp"
#include "graphics/Shader.hpp"

// Interface do passe de neblina baseado em distância e profundidade.
class Fog {
public:
    Fog();

    void apply(const FullscreenQuad& quad,
               unsigned int sceneColor,
               unsigned int sceneDepth,
               const RenderSettings& settings);

private:
    Shader shader_;
};