#include "core/Application.h"

#include <SDL3/SDL.h>
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "render/Vertex.h"
#include "util/FileIO.h"
#include "util/Log.h"

namespace Core {

Application::Application() = default;
Application::~Application() = default;

bool Application::Init() {
    m_window = std::make_unique<Window>("Torus", m_windowWidth, m_windowHeight);
    if (!m_window->IsValid()) {
        Log::Error("Window failed to initialize");
        return false;
    }

    if (!InitGeometry())
        return false;
    if (!InitShaders())
        return false;

    glEnable(GL_DEPTH_TEST);
    glViewport(0, 0, m_windowWidth, m_windowHeight);

    m_lastTicks = SDL_GetTicks();
    m_running = true;
    return true;
}

bool Application::InitGeometry() {
    using Render::Vertex;

    std::vector<Vertex> vertices = {
        // front face (+Z)
        {{-0.5f, -0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}},
        {{0.5f, -0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}},
        {{0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}},
        {{-0.5f, 0.5f, 0.5f}, {1.0f, 1.0f, 0.0f}},
        // back face (-Z)
        {{-0.5f, -0.5f, -0.5f}, {1.0f, 0.5f, 0.0f}},
        {{0.5f, -0.5f, -0.5f}, {0.5f, 1.0f, 0.0f}},
        {{0.5f, 0.5f, -0.5f}, {0.0f, 0.5f, 1.0f}},
        {{-0.5f, 0.5f, -0.5f}, {1.0f, 0.0f, 1.0f}},
    };

    std::vector<unsigned int> indices = {
        0, 1, 2, 2, 3, 0, // front
        4, 5, 6, 6, 7, 4, // back
        0, 1, 5, 5, 4, 0, // bottom
        2, 3, 7, 7, 6, 2, // top
        1, 2, 6, 6, 5, 1, // right
        0, 3, 7, 7, 4, 0, // left
    };

    m_cube = std::make_unique<Render::Mesh>(vertices, indices);
    return true;
}

bool Application::InitShaders() {
    std::string base = FileIO::ExecutableDir();
    const std::string vertPath = base + "assets/shaders/default.vert";
    const std::string fragPath = base + "assets/shaders/default.frag";

    if (!m_shader.LoadFromFiles(vertPath, fragPath)) {
        Log::Error("Shader loading failed");
        return false;
    }

    m_mvpLocation = m_shader.UniformLocation("uMVP");
    if (m_mvpLocation < 0) {
        Log::Error("Uniform 'uMVP' not found in shader program");
        return false;
    }
    return true;
}

void Application::HandleEvent(const SDL_Event &e) {
    if (e.type == SDL_EVENT_QUIT) {
        m_running = false;
    } else if (e.type == SDL_EVENT_WINDOW_RESIZED ||
               e.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
        SDL_GetWindowSizeInPixels(m_window->Handle(), &m_windowWidth,
                                  &m_windowHeight);
        if (m_windowWidth > 0 && m_windowHeight > 0)
            glViewport(0, 0, m_windowWidth, m_windowHeight);
    }
}

void Application::Update(float /*dt*/) {
    // Nothing to update yet — cube motion is driven by absolute time in
    // Render().
}

void Application::Render() {
    glClearColor(0.10f, 0.10f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    const float t = static_cast<float>(SDL_GetTicks()) / 1000.0f;

    glm::mat4 model =
        glm::rotate(glm::mat4(1.0f), t, glm::vec3(0.5f, 1.0f, 0.0f));
    glm::mat4 view =
        glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -3.0f));

    const float aspect = (m_windowHeight > 0)
                             ? static_cast<float>(m_windowWidth) /
                                   static_cast<float>(m_windowHeight)
                             : 1.0f;

    glm::mat4 proj =
        glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);
    glm::mat4 mvp = proj * view * model;

    m_shader.Bind();
    glUniformMatrix4fv(m_mvpLocation, 1, GL_FALSE, glm::value_ptr(mvp));
    m_cube->Draw();

    SDL_GL_SwapWindow(m_window->Handle());
}

int Application::Run() {
    while (m_running) {
        SDL_Event event;
        while (SDL_PollEvent(&event))
            HandleEvent(event);

        const Uint64 now = SDL_GetTicks();
        const float dt = static_cast<float>(now - m_lastTicks) / 1000.0f;
        m_lastTicks = now;

        Update(dt);
        Render();
    }
    return 0;
}

} // namespace Core
