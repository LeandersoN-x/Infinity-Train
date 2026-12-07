#include "effects/PostProcessing.hpp"

#include <GL/glew.h>

PostProcessing::PostProcessing()
    : shader_(shaderPath("fullscreen.glsl"), shaderPath("postprocess.glsl")) {
    shader_.use();
    shader_.setInt("sourceTex", 0);
}

// Encaminha textura e parâmetros para o shader final da imagem
void PostProcessing::apply(const FullscreenQuad& quad,
                           unsigned int source,
                           float time,
                           const glm::vec2& resolution,
                           const RenderSettings& settings) {
    shader_.use();

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, source);

    shader_.setFloat("time", time);
    shader_.setVec2("resolution", resolution);
    shader_.setFloat("grainStrength", settings.grainStrength);
    shader_.setFloat("vignetteStrength", settings.vignetteStrength);
    shader_.setFloat("saturation", settings.saturation);
    shader_.setVec3("tint", settings.gradeTint);
    shader_.setFloat("gradeStrength", settings.gradeStrength);
    shader_.setFloat("ditherLevels", settings.ditherLevels);

    quad.draw();
}