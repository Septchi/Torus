#pragma once

#include "core/Window.h"
#include "render/Mesh.h"
#include "render/Shader.h"

#include <SDL3/SDL_events.h>
#include <glm/glm.hpp>
#include <memory>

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
    bool InitGeometry();
    bool InitShaders();
    void HandleEvent(const SDL_Event &e);

    void Update(float dt);
    void Render();

    std::unique_ptr<Window> m_window;
    std::unique_ptr<Render::Mesh> m_cube;
    Render::Shader m_shader;

    int m_mvpLocation = -1;
    int m_windowWidth = 1080;
    int m_windowHeight = 720;
    bool m_running = false;

    Uint64 m_lastTicks;
};

} // namespace Core
