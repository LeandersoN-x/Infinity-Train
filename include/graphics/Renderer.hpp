#pragma once

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

#include "effects/Fog.hpp"
#include "effects/PostProcessing.hpp"
#include "graphics/FullscreenQuad.hpp"
#include "graphics/GpuMesh.hpp"
#include "graphics/RenderSettings.hpp"
#include "graphics/Shader.hpp"

// Pipeline: cena em FBO de baixa resolução -> neblina -> pós-processamento -> tela.
class Renderer {
public:
    explicit Renderer(const RenderSettings& settings);
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    void beginFrame(int windowWidth, int windowHeight, float time);
    void setCamera(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& eye);
    void drawOpaque(const GpuMesh& mesh, const glm::mat4& model);
    void drawTransparent(const GpuMesh& mesh, const glm::mat4& model);
    void endFrame(float time);

    Shader& sceneShader() { return sceneShader_; }

private:
    RenderSettings settings_;
    Shader sceneShader_;
    Fog fog_;
    PostProcessing post_;
    FullscreenQuad quad_;

    unsigned int atlas_ = 0;
    unsigned int sceneFbo_ = 0;
    unsigned int sceneColor_ = 0;
    unsigned int sceneDepth_ = 0;
    unsigned int fogFbo_ = 0;
    unsigned int fogColor_ = 0;
    int internalWidth_ = 0;
    int internalHeight_ = 0;
    int windowWidth_ = 0;
    int windowHeight_ = 0;

    void createAtlas();
    void ensureTargets(int windowWidth, int windowHeight);
    void releaseTargets();
};