#include "camera.hpp"
#include <cmath>

display::display() {
  SDL_Init(SDL_INIT_VIDEO);
  SDL_CreateWindowAndRenderer("engine-test", 512, 512,
                              SDL_WINDOW_MAXIMIZED | SDL_WINDOW_OPENGL, &win,
                              &ren);
  SDL_SetRenderDrawColor(ren, 0, 0, 0, 0);
  SDL_RenderClear(ren);
  SDL_GetWindowSize(win, &screenw, &screenh);
}

bool display::issomewhatvisible(Vec3 a, Vec3 b, Vec3 c) {
    return true;
};

SDL_FPoint display::displayconvert(Vec3 c) {
  Vec3 tpos = pos - c;
  // yaw
  float x1 = tpos.x * cos(yaw) - tpos.z * sin(yaw);
  float y1 = tpos.y;
  float z1 = tpos.x * cos(yaw) + tpos.z * sin(yaw);
  // pitch
  float x2 = x1;
  float y2 = y1 * cos(pitch) - z1 * sin(pitch);
  float z2 = y1 * cos(pitch) + z1 * sin(pitch);
  // there is no roll in ba sing se
  float sdx = (1 / tan(fov / 2)) * screenw / 2;
  float sdy = (1 / tan(fov / 2)) * screenh / 2;
  return {static_cast<float>(screenw) / 2 + sdx,
          static_cast<float>(screenh) / 2 - sdy};
}

static const std::vector<std::vector<int>> coords{
    {0, 1, 5, 0, 5, 4}, {1, 3, 7, 1, 7, 5}, {3, 2, 6, 3, 6, 7},
    {2, 0, 4, 2, 4, 6}, {4, 5, 7, 4, 7, 6}, {2, 1, 0, 2, 3, 1},
};

void display::update(std::vector<Object> *m) {
  static std::vector<SDL_Vertex> fi;
  static std::vector<Vec3> tmp;
  static triangle t1;
  static SDL_Vertex t2;
  int total = 0;
  // for all object
  for (Object &i : *m) {
    // could also pass the tmp directly
    tmp = i.getcords();
    // for all sides
    for (int j = 0; j < 6; ++j) {
      t1 = {tmp[coords[j][0]], tmp[coords[j][1]], tmp[coords[j][2]]};
      // if doesnt get culled
      if (issomewhatvisible(tmp[coords[j][0]], tmp[coords[j][1]], tmp[coords[j][2]])) {
        // add sdl_vertex to fi
        for (int k = 0; k < 6; ++k) {
          // add all
          ++total;
          t2.position = displayconvert(tmp[coords[j][k]]);
          fi.emplace_back(t2);
        }
      }
    }
  }

  SDL_SetRenderDrawColor(ren, 0, 0, 0, 0);
  SDL_RenderClear(ren);
  SDL_RenderGeometry(ren, NULL, fi.data(), total, NULL, 0);
}