// src/core/Application.cpp
#include "core/Application.h"

#include <SDL3/SDL.h>

#include "util/FileIO.h"
#include "util/Log.h"

namespace Core {

Application::Application() = default;
Application::~Application() = default;

bool Application::Init() {
    m_window = std::make_unique<Window>("Torus", 1280, 720);
    if (!m_window->IsValid()) {
        return false;
    }

    m_running = true;

    m_triangleShader.LoadFromFiles(
        FileIO::ResolveAssetPath("assets/shaders/triangle.vert"),
        FileIO::ResolveAssetPath("assets/shaders/triangle.frag"));

    // Full-screen triangle: no VBO needed if you use gl_VertexID,
    // but a VBO is more explicit.
    float verts[] = {
        -0.5f, -0.5f, 0.5f, -0.5f, 0.0f, 0.5f,
    };
    glGenVertexArrays(1, &m_vao);
    glBindVertexArray(m_vao);
    glGenBuffers(1, &m_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);
    return true;
}

int Application::Run() {
    while (m_running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                m_running = false;
            }
            // Window close (e.g. Alt+F4) also produces SDL_EVENT_QUIT
            // on most platforms, so the check above is sufficient.
        }

        // Rendering will happen here in the next step.
        glViewport(0, 0, 1280, 720);
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        m_triangleShader.Bind();
        glBindVertexArray(m_vao);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        // For now, yield the CPU briefly so the loop doesn't spin at 100%.
        SDL_GL_SwapWindow(m_window->Handle());
    }
    if (m_vbo)
        glDeleteBuffers(1, &m_vbo);
    if (m_vao)
        glDeleteVertexArrays(1, &m_vao);
    return 0;
}

} // namespace Core
