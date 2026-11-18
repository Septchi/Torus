#include "render/Shader.h"

#include <SDL3/SDL.h>
#include <vector>

#include "util/FileIO.h"
#include "util/Log.h"

namespace Render {

namespace {

std::string StageName(GLenum type) {
    return type == GL_VERTEX_SHADER ? "vertex" : "fragment";
}

} // namespace

Shader::~Shader() {
    if (m_program != 0) {
        glDeleteProgram(m_program);
    }
}

Shader::Shader(Shader &&other) noexcept : m_program(other.m_program) {
    other.m_program = 0;
}

Shader &Shader::operator=(Shader &&other) noexcept {
    if (this != &other) {
        if (m_program != 0) {
            glDeleteProgram(m_program);
        }
        m_program = other.m_program;
        other.m_program = 0;
    }
    return *this;
}

GLuint Shader::CompileStage(GLenum type, const std::string &source,
                            const std::string &debugName) {
    GLuint shader = glCreateShader(type);
    const char *src = source.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint ok = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (ok == GL_FALSE) {
        GLint length = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
        std::vector<char> log(length > 1 ? length : 1);
        glGetShaderInfoLog(shader, length, nullptr, log.data());
        Log::Error(StageName(type) + " shader compile failed (" + debugName +
                   "):\n" + std::string(log.data()));
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

bool Shader::LoadFromFiles(const std::string &vertPath,
                           const std::string &fragPath) {
    std::string vertSrc = FileIO::ReadText(vertPath);
    std::string fragSrc = FileIO::ReadText(fragPath);
    if (vertSrc.empty() || fragSrc.empty()) {
        Log::Error("Shader source empty or unreadable: " + vertPath + ", " +
                   fragPath);
        return false;
    }

    GLuint vs = CompileStage(GL_VERTEX_SHADER, vertSrc, vertPath);
    GLuint fs = CompileStage(GL_FRAGMENT_SHADER, fragSrc, fragPath);
    if (vs == 0 || fs == 0) {
        if (vs)
            glDeleteShader(vs);
        if (fs)
            glDeleteShader(fs);
        return false;
    }

    GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);

    // Shaders are no longer needed after linking succeeds or fails.
    glDetachShader(program, vs);
    glDetachShader(program, fs);
    glDeleteShader(vs);
    glDeleteShader(fs);

    GLint ok = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &ok);
    if (ok == GL_FALSE) {
        GLint length = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
        std::vector<char> log(length > 1 ? length : 1);
        glGetProgramInfoLog(program, length, nullptr, log.data());
        Log::Error("Shader link failed (" + vertPath + " + " + fragPath +
                   "):\n" + std::string(log.data()));
        glDeleteProgram(program);
        return false;
    }

    if (m_program != 0) {
        glDeleteProgram(m_program);
    }
    m_program = program;
    return true;
}

void Shader::Bind() const { glUseProgram(m_program); }

} // namespace Render
