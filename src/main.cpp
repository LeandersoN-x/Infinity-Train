#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <exception>
#include <iostream>

#include "effects/Lighting.hpp"
#include "graphics/RenderSettings.hpp"
#include "graphics/Renderer.hpp"
#include "scene/Train.hpp"
#include "scene/Tunnel.hpp"

namespace {
constexpr int INITIAL_WIDTH = 1280;
constexpr int INITIAL_HEIGHT = 720;

void framebufferSizeCallback(GLFWwindow*, int width, int height) {
    glViewport(0, 0, width, height);
}

void glfwErrorCallback(int code, const char* description) {
    std::cerr << "GLFW (" << code << "): " << description << '\n';
}

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}
}

int main() {
// cria a janela, monta a cena e executa o ciclo de renderização.
// inicializa uma janela OpenGL 3.3 core antes de carregar recursos da cena.
    glfwSetErrorCallback(glfwErrorCallback);
    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);

    if (!glfwInit()) {
        std::cerr << "Falha ao inicializar GLFW.\n";
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(
        INITIAL_WIDTH, INITIAL_HEIGHT, "Infinity Train", nullptr, nullptr
    );

    if (!window) {
        std::cerr << "Falha ao criar janela GLFW.\n";
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSwapInterval(1);

    glewExperimental = GL_TRUE;
    const GLenum glewStatus = glewInit();

    if (glewStatus != GLEW_OK) {
        std::cerr << "Falha ao inicializar GLEW: "
                  << glewGetErrorString(glewStatus) << '\n';
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    glGetError();

    std::cout << "OpenGL: " << glGetString(GL_VERSION) << '\n';
    std::cout << "GPU: " << glGetString(GL_RENDERER) << '\n';

    glDisable(GL_CULL_FACE);

    try {
        // RenderSettings define qualidade; Train/Tunnel fornecem malhas; Lighting usa a posição das lâmpadas.
        const RenderSettings settings;
        Renderer renderer(settings);

        Train train;
        train.build();

        Tunnel tunnel;
        tunnel.build();

        Lighting lighting(train.ceilingLights());

        // Câmera baixa e central.
        // O alvo é mais profundo para reforçar o corredor vazio e simétrico.
        const glm::vec3 cameraPosition(0.0f, 1.72f, 4.25f);
        const glm::vec3 cameraTarget(0.0f, 1.18f, -9.5f);
        const glm::mat4 view = glm::lookAt(
            cameraPosition, cameraTarget, glm::vec3(0.0f, 1.0f, 0.0f)
        );
        const glm::mat4 identity(1.0f);

        double previousTime = glfwGetTime();
        float elapsed = 0.0f;

        while (!glfwWindowShouldClose(window)) {
            // Atualiza tempo e animações independentemente da taxa de quadros.
            processInput(window);

            int width = 0;
            int height = 0;
            glfwGetFramebufferSize(window, &width, &height);

            if (height == 0) {
                glfwPollEvents();
                continue;
            }

            const double now = glfwGetTime();
            const float deltaTime = std::min(static_cast<float>(now - previousTime), 0.1f);
            previousTime = now;
            elapsed += deltaTime;

            tunnel.update(deltaTime);
            lighting.update(elapsed, tunnel.glow());

            const float aspect = static_cast<float>(width) / static_cast<float>(height);
            const glm::mat4 projection = glm::perspective(
                glm::radians(58.0f), aspect, settings.nearPlane, settings.farPlane
            );

            renderer.beginFrame(width, height, elapsed);
            renderer.setCamera(view, projection, cameraPosition);
            lighting.apply(renderer.sceneShader());

            tunnel.draw(renderer);
            renderer.drawOpaque(train.opaqueMesh(), identity);
            renderer.drawTransparent(train.glassMesh(), identity);

            renderer.endFrame(elapsed);

            glfwSwapBuffers(window);
            glfwPollEvents();
        }
    } catch (const std::exception& error) {
        std::cerr << "Erro: " << error.what() << '\n';
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}