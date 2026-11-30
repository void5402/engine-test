#pragma once

#include "objects.hpp"
#include <SDL3/SDL.h>

#define M_PI 3.14159265358979323846

struct triangle {
  Vec3 a, b, c;
};
struct Vec2 {
    float x,y;
};

class display {
private:
  SDL_Window *win = nullptr;
  SDL_Renderer *ren = nullptr;
  bool issomewhatvisible(Vec3 a, Vec3 b, Vec3 c);
  SDL_FPoint displayconvert(Vec3);
  SDL_Texture * sus = nullptr;
public:
  Vec3 pos{0,0,0};
  float yaw{0},pitch{0},roll{0};
  float fov = M_PI / 2;
  int screenw , screenh;
  void update(std::vector<Object> *);
  bool events();
  display();
};