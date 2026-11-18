#pragma once

#include <glad/glad.h>
#include <string>

namespace Render {

class Shader {
  public:
    Shader() = default;
    ~Shader();

    Shader(const Shader &) = delete;
    Shader &operator=(const Shader &) = delete;

    Shader(Shader &&other) noexcept;
    Shader &operator=(Shader &&other) noexcept;

    // Compiles and links a vertex/fragment pair.
    // Returns false on any failure; errors are logged via Log::Error.
    bool LoadFromFiles(const std::string &vertPath,
                       const std::string &fragPath);

    void Bind() const;

    GLuint Program() const { return m_program; }
    bool IsValid() const { return m_program != 0; }

  private:
    GLuint m_program = 0;

    static GLuint CompileStage(GLenum type, const std::string &source,
                               const std::string &debugName);
};

} // namespace Render
