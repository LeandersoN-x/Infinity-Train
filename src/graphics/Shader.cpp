#include "graphics/Shader.hpp"

#include <GL/glew.h>
#include <fstream>
#include <sstream>
#include <stdexcept>

std::string Shader::readFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Não foi possível abrir o shader: " + path);
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

unsigned int Shader::compile(unsigned int type, const std::string& source) {
    const unsigned int shader = glCreateShader(type);
    const char* sourcePtr = source.c_str();
    glShaderSource(shader, 1, &sourcePtr, nullptr);
    glCompileShader(shader);

    int success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (success != GL_TRUE) {
        int logLength = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
        std::string log(static_cast<std::size_t>(logLength), '\0');
        glGetShaderInfoLog(shader, logLength, nullptr, log.data());
        glDeleteShader(shader);
        throw std::runtime_error("Erro ao compilar shader:\n" + log);
    }

    return shader;
}

Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath) {
    const unsigned int vertex = compile(GL_VERTEX_SHADER, readFile(vertexPath));

    unsigned int fragment = 0;
    try {
        fragment = compile(GL_FRAGMENT_SHADER, readFile(fragmentPath));
    } catch (...) {
        glDeleteShader(vertex);
        throw;
    }

    programId = glCreateProgram();
    glAttachShader(programId, vertex);
    glAttachShader(programId, fragment);
    glLinkProgram(programId);

    int success = GL_FALSE;
    glGetProgramiv(programId, GL_LINK_STATUS, &success);

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    if (success != GL_TRUE) {
        int logLength = 0;
        glGetProgramiv(programId, GL_INFO_LOG_LENGTH, &logLength);
        std::string log(static_cast<std::size_t>(logLength), '\0');
        glGetProgramInfoLog(programId, logLength, nullptr, log.data());
        glDeleteProgram(programId);
        programId = 0;
        throw std::runtime_error("Erro ao vincular programa de shaders:\n" + log);
    }
}

Shader::~Shader() {
    if (programId != 0) {
        glDeleteProgram(programId);
    }
}

void Shader::use() const {
    glUseProgram(programId);
}

int Shader::location(const std::string& name) const {
    const auto found = uniformCache.find(name);
    if (found != uniformCache.end()) {
        return found->second;
    }

    const int loc = glGetUniformLocation(programId, name.c_str());
    uniformCache.emplace(name, loc);
    return loc;
}

void Shader::setInt(const std::string& name, int value) const {
    glUniform1i(location(name), value);
}

void Shader::setFloat(const std::string& name, float value) const {
    glUniform1f(location(name), value);
}

void Shader::setVec2(const std::string& name, const glm::vec2& value) const {
    glUniform2fv(location(name), 1, &value[0]);
}

void Shader::setVec3(const std::string& name, const glm::vec3& value) const {
    glUniform3fv(location(name), 1, &value[0]);
}

void Shader::setMat4(const std::string& name, const glm::mat4& value) const {
    glUniformMatrix4fv(location(name), 1, GL_FALSE, &value[0][0]);
}

void Shader::setVec3Array(const std::string& name, const std::vector<glm::vec3>& values) const {
    if (values.empty()) {
        return;
    }
    glUniform3fv(location(name + "[0]"), static_cast<GLsizei>(values.size()), &values[0][0]);
}

void Shader::setVec4Array(const std::string& name, const glm::vec4* values, int count) const {
    if (values == nullptr || count <= 0) {
        return;
    }
    glUniform4fv(location(name + "[0]"), count, &values[0][0]);
}

// Carrega, compila, vincula shaders e aplica uniforms por nome.