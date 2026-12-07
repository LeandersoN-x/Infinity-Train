#include "graphics/Renderer.hpp"

#include <GL/glew.h>

#include <algorithm>
#include <stdexcept>
#include <string>

#include "graphics/TextureGenerator.hpp"
#include "procedural/MaterialGenerator.hpp"

namespace {
unsigned int createTexture(int width, int height, GLenum internalFormat,
                           GLenum format, GLenum type) {
    unsigned int texture = 0;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, static_cast<GLint>(internalFormat), width, height,
                 0, format, type, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);
    return texture;
}

void checkFramebuffer(const char* name) {
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        throw std::runtime_error(std::string("Framebuffer incompleto: ") + name);
    }
}
}

Renderer::Renderer(const RenderSettings& settings)
    : settings_(settings),
      sceneShader_(shaderPath("vertex.glsl"), shaderPath("fragment.glsl")) {
    createAtlas();

    sceneShader_.use();
    sceneShader_.setInt("atlas", 0);

    const auto rects = Materials::tileRects();
    const auto params = Materials::allParams();
    sceneShader_.setVec4Array("tileRect", rects.data(), Materials::TileCount);
    sceneShader_.setVec4Array("materialParams", params.data(), Materials::TileCount);
}

Renderer::~Renderer() {
    releaseTargets();
    if (atlas_) {
        glDeleteTextures(1, &atlas_);
    }
}

void Renderer::createAtlas() {
    const auto image = TextureGenerator::createMaterialAtlas();

    glGenTextures(1, &atlas_);
    glBindTexture(GL_TEXTURE_2D, atlas_);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, image.width, image.height, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, image.pixels.data());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Renderer::releaseTargets() {
    if (sceneFbo_) glDeleteFramebuffers(1, &sceneFbo_);
    if (fogFbo_) glDeleteFramebuffers(1, &fogFbo_);
    if (sceneColor_) glDeleteTextures(1, &sceneColor_);
    if (sceneDepth_) glDeleteTextures(1, &sceneDepth_);
    if (fogColor_) glDeleteTextures(1, &fogColor_);
    sceneFbo_ = fogFbo_ = 0;
    sceneColor_ = sceneDepth_ = fogColor_ = 0;
    internalWidth_ = internalHeight_ = 0;
}

void Renderer::ensureTargets(int windowWidth, int windowHeight) {
    // Redimensiona texturas e framebuffers somente quando necessário.
    windowWidth_ = windowWidth;
    windowHeight_ = windowHeight;

    const int width = std::max(1, static_cast<int>(windowWidth * settings_.renderScale));
    const int height = std::max(1, static_cast<int>(windowHeight * settings_.renderScale));

    if (sceneFbo_ != 0 && width == internalWidth_ && height == internalHeight_) {
        return;
    }

    releaseTargets();
    internalWidth_ = width;
    internalHeight_ = height;

    sceneColor_ = createTexture(width, height, GL_RGBA8, GL_RGBA, GL_UNSIGNED_BYTE);
    sceneDepth_ = createTexture(width, height, GL_DEPTH_COMPONENT24,
                                GL_DEPTH_COMPONENT, GL_UNSIGNED_INT);
    fogColor_ = createTexture(width, height, GL_RGBA8, GL_RGBA, GL_UNSIGNED_BYTE);

    glGenFramebuffers(1, &sceneFbo_);
    glBindFramebuffer(GL_FRAMEBUFFER, sceneFbo_);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, sceneColor_, 0);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, sceneDepth_, 0);
    checkFramebuffer("cena");

    glGenFramebuffers(1, &fogFbo_);
    glBindFramebuffer(GL_FRAMEBUFFER, fogFbo_);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, fogColor_, 0);
    checkFramebuffer("neblina");

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Renderer::beginFrame(int windowWidth, int windowHeight, float time) {
    // Renderiza opacos e transparências em textura antes dos passes finais

    ensureTargets(windowWidth, windowHeight);

    glBindFramebuffer(GL_FRAMEBUFFER, sceneFbo_);
    glViewport(0, 0, internalWidth_, internalHeight_);

    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    glClearColor(0.008f, 0.008f, 0.008f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    sceneShader_.use();
    sceneShader_.setFloat("time", time);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, atlas_);
}

void Renderer::setCamera(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& eye) {
    sceneShader_.setMat4("view", view);
    sceneShader_.setMat4("projection", projection);
    sceneShader_.setVec3("viewPos", eye);
}

void Renderer::drawOpaque(const GpuMesh& mesh, const glm::mat4& model) {
    sceneShader_.setMat4("model", model);
    mesh.draw();
}

void Renderer::drawTransparent(const GpuMesh& mesh, const glm::mat4& model) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    sceneShader_.setMat4("model", model);
    mesh.draw();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void Renderer::endFrame(float time) {
    // Aplica neblina em FBO próprio e devolve a imagem final à tela

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);

    glBindFramebuffer(GL_FRAMEBUFFER, fogFbo_);
    glViewport(0, 0, internalWidth_, internalHeight_);
    glClear(GL_COLOR_BUFFER_BIT);
    fog_.apply(quad_, sceneColor_, sceneDepth_, settings_);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, windowWidth_, windowHeight_);
    post_.apply(quad_, fogColor_, time,
                glm::vec2(static_cast<float>(internalWidth_),
                          static_cast<float>(internalHeight_)),
                settings_);
}