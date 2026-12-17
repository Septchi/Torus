#include "core/Application.h"

#include <SDL3/SDL.h>
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "render/Primitives.h"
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

    if (!InitShaders())
        return false;

    InitScene();

    glEnable(GL_DEPTH_TEST);
    glViewport(0, 0, m_windowWidth, m_windowHeight);

    m_lastTicks = SDL_GetTicks();
    m_running = true;
    return true;
}

bool Application::InitShaders() {
    const std::string base = FileIO::ExecutableDir();
    if (!m_shader.LoadFromFiles(base + "assets/shaders/default.vert",
                                base + "assets/shaders/default.frag")) {
        Log::Error("Shader load failed");
        return false;
    }

    m_modelLoc = m_shader.UniformLocation("uModel");
    m_viewProjLoc = m_shader.UniformLocation("uViewProj");
    if (m_modelLoc < 0 || m_viewProjLoc < 0) {
        Log::Error("Shader is missing uModel or uViewProj uniform");
        return false;
    }
    return true;
}

void Application::InitScene() {
    using namespace Render;

    // ---- 1. Register every mesh ONCE ----
    m_meshes.Load("cube", Primitives::Cube(0.5f));
    // m_meshes.Load("plane", Primitives::Plane(3.0f));

    // ---- 2. Place instances in the scene (no GPU calls) ----
    RenderObject cube;
    cube.meshKey = "cube";
    cube.position = {0.0f, 0.0f, 0.0f};
    cube.rotationAngle = 0.5f;
    cube.rotationSpeed = 1.0f;
    m_scene.Add(cube);

    RenderObject cube2 = cube; // reuse the template!
    cube2.position = {1.5f, 0.5f, 0.0f};
    cube2.scale = {0.5f, 0.5f, 0.5f};
    cube2.rotationSpeed = -2.0f;
    // m_scene.Add(cube2);

    // RenderObject ground;
    // ground.meshKey = "plane";
    // ground.position = {0.0f, 0.0f, 0.0f};
    // m_scene.Add(ground);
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

    const float aspect = (m_windowHeight > 0)
                             ? static_cast<float>(m_windowWidth) /
                                   static_cast<float>(m_windowHeight)
                             : 1.0f;

    glm::mat4 view =
        glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -3.0f));
    glm::mat4 proj =
        glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);
    glm::mat4 viewProj = proj * view;

    m_shader.Bind();
    glUniformMatrix4fv(m_viewProjLoc, 1, GL_FALSE, glm::value_ptr(viewProj));

    for (const auto &obj : m_scene.Objects()) {
        Render::Mesh *mesh = m_meshes.Get(obj.meshKey);
        if (!mesh) {
            Log::Warn("RenderObject references unknown mesh: " + obj.meshKey);
            continue;
        }
        const glm::mat4 model = obj.Model();
        glUniformMatrix4fv(m_modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        mesh->Draw();
    }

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
