#pragma once

struct SDL_Window;
struct SDL_GLContextState;
using SDL_GLContext = SDL_GLContextState *;

namespace Core {

class Window {
public:
  Window(const char *title, int width, int height);
  ~Window();

  Window(const Window &) = delete;
  Window &operator=(const Window &) = delete;

  SDL_Window *Handle() const { return m_window; }
  bool IsValid() const { return m_window != nullptr; }
  SDL_GLContext GLContext() const { return m_glContext; }

private:
  SDL_Window *m_window = nullptr;
  SDL_GLContext m_glContext = nullptr;
};

} // namespace Core
