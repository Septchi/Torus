#pragma once

#include "core/Window.h"
#include "render/Shader.h"
#include <memory>
#include <glm/glm.hpp>

namespace Core {

class Application {
  public:
    Application();
    ~Application();

    Application(const Application &) = delete;
    Application &operator=(const Application &) = delete;

    // Returns false if initialization failed.
    bool Init();

    // Runs the main loop. Returns exit code.
    int Run();

  private:
    std::unique_ptr<Window> m_window;
    bool m_running = false;
    Render::Shader m_triangleShader;
    GLuint m_vao = 0;
    GLuint m_vbo = 0;
    GLuint m_ebo = 0;
    glm::mat4 m_mvpMatrix;
};

} // namespace Core
