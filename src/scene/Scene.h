#pragma once
namespace Scene {

class Scene {
public:
  void Update(float deltaTime);
  // Rendering will later take an SDL_GPUCommandBuffer*.
};

} // namespace Scene
