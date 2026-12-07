#include "effects/Fog.hpp"

#include <GL/glew.h>

Fog::Fog()
    : shader_(shaderPath("fullscreen.glsl"), shaderPath("fog.glsl")) {
    shader_.use();
    shader_.setInt("sceneColor", 0);
    shader_.setInt("sceneDepth", 1);
}

// Aplica neblina baseada na profundidade usando textura de cor e depth buffer
void Fog::apply(const FullscreenQuad& quad,
                unsigned int sceneColor,
                unsigned int sceneDepth,
                const RenderSettings& settings) {
    shader_.use();

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, sceneColor);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, sceneDepth);

    shader_.setFloat("nearPlane", settings.nearPlane);
    shader_.setFloat("farPlane", settings.farPlane);
    shader_.setFloat("fogDensity", settings.fogDensity);
    shader_.setFloat("fogStart", settings.fogStart);
    shader_.setVec3("fogColor", settings.fogColor);

    quad.draw();
}