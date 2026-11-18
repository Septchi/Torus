// src/core/Window.cpp
#include "core/Window.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_video.h>
#include <glad/glad.h>

#include "util/Log.h"

namespace Core {

Window::Window(const char *title, int width, int height) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        Log::Error(SDL_GetError());
        return;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,
                        SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    m_window = SDL_CreateWindow(title, width, height,
                                SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    if (m_window == nullptr) {
        Log::Error(SDL_GetError());
        SDL_Quit();
    }
    m_glContext = SDL_GL_CreateContext(m_window);
    if (!m_glContext) {
        Log::Error(SDL_GetError());
        return;
    }
    SDL_GL_MakeCurrent(m_window, m_glContext);
    if (!gladLoadGLLoader(
            reinterpret_cast<GLADloadproc>(SDL_GL_GetProcAddress))) {
        Log::Error("Failed to initialize GLAD");
        return;
    }
}

Window::~Window() {
    if (m_glContext)
        SDL_GL_DestroyContext(m_glContext);
    if (m_window)
        SDL_DestroyWindow(m_window);
    // Only quit the subsystem if this was the only window.
    // For a single-window engine this is safe.
    SDL_Quit();
}

} // namespace Core
