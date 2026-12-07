#pragma once

#include <string>
#include <unordered_map>
#include <vector>

#include <glm/mat4x4.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

// Caminho absoluto de um shader em SHADER_DIR (definido pelo CMake).
inline std::string shaderPath(const std::string& fileName) {
    return std::string(SHADER_DIR) + "/" + fileName;
}

// Interface para carregar, vincular e enviar uniforms a um programa GLSL.
class Shader {
public:
    Shader(const std::string& vertexPath, const std::string& fragmentPath);
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    void use() const;

    void setInt(const std::string& name, int value) const;
    void setFloat(const std::string& name, float value) const;
    void setVec2(const std::string& name, const glm::vec2& value) const;
    void setVec3(const std::string& name, const glm::vec3& value) const;
    void setMat4(const std::string& name, const glm::mat4& value) const;
    void setVec3Array(const std::string& name, const std::vector<glm::vec3>& values) const;
    void setVec4Array(const std::string& name, const glm::vec4* values, int count) const;

private:
    unsigned int programId = 0;
    mutable std::unordered_map<std::string, int> uniformCache;

    static std::string readFile(const std::string& path);
    static unsigned int compile(unsigned int type, const std::string& source);
    int location(const std::string& name) const;
};