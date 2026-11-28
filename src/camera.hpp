#pragma once

#include "objects.hpp"
#include <SDL3/SDL.h>

class Camera {
private:
    SDL_Window * win = nullptr;
    SDL_Renderer * ren = nullptr;
public:
  float x, y, z = 0;
  float yaw, pitch = 0;
  void render(std::vector<Object> &m);
  Camera();
};