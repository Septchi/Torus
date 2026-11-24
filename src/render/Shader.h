#pragma once

#include <string>

namespace Render {

class Shader {
  public:
    Shader() = default;
    ~Shader();

    Shader(const Shader &) = delete;
    Shader &operator=(const Shader &) = delete;

    bool LoadFromFiles(const std::string &vertPath,
                       const std::string &fragPath);
    bool LoadFromSource(const std::string &vertSrc, const std::string &fragSrc);

    void Bind() const;
    int UniformLocation(const char *name) const;
    unsigned int Program() const { return m_program; }
    bool IsValid() const { return m_program != 0; }

  private:
    static unsigned int CompileStage(unsigned int type,
                                     const std::string &source,
                                     const char *stageName);

    unsigned int m_program = 0;
};

} // namespace Render
