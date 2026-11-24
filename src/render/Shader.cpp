#include "render/Shader.h"

#include <glad/glad.h>
#include <vector>

#include "util/FileIO.h"
#include "util/Log.h"

namespace Render {

Shader::~Shader() {
    if (m_program)
        glDeleteProgram(m_program);
}

unsigned int Shader::CompileStage(unsigned int type, const std::string &source,
                                  const char *stageName) {
    unsigned int shader = glCreateShader(type);
    const char *src = source.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    int success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        int len = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &len);
        std::vector<char> log(len > 0 ? len : 1, '\0');
        glGetShaderInfoLog(shader, len, nullptr, log.data());
        Log::Error(std::string(stageName) + " compile failed:\n" + log.data());
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

bool Shader::LoadFromSource(const std::string &vertSrc,
                            const std::string &fragSrc) {
    unsigned int vs = CompileStage(GL_VERTEX_SHADER, vertSrc, "Vertex shader");
    if (!vs)
        return false;
    unsigned int fs =
        CompileStage(GL_FRAGMENT_SHADER, fragSrc, "Fragment shader");
    if (!fs) {
        glDeleteShader(vs);
        return false;
    }

    unsigned int program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);

    glDeleteShader(vs);
    glDeleteShader(fs);

    int success = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        int len = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &len);
        std::vector<char> log(len > 0 ? len : 1, '\0');
        glGetProgramInfoLog(program, len, nullptr, log.data());
        Log::Error(std::string("Program link failed:\n") + log.data());
        glDeleteProgram(program);
        return false;
    }

    if (m_program)
        glDeleteProgram(m_program);
    m_program = program;
    return true;
}

bool Shader::LoadFromFiles(const std::string &vertPath,
                           const std::string &fragPath) {
    const std::string vert = FileIO::ReadText(vertPath);
    if (vert.empty()) {
        Log::Error("Empty vertex shader: " + vertPath);
        return false;
    }
    const std::string frag = FileIO::ReadText(fragPath);
    if (frag.empty()) {
        Log::Error("Empty fragment shader: " + fragPath);
        return false;
    }
    return LoadFromSource(vert, frag);
}

void Shader::Bind() const { glUseProgram(m_program); }

int Shader::UniformLocation(const char *name) const {
    return glGetUniformLocation(m_program, name);
}

} // namespace Render
