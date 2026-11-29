#include "camera.hpp"

display::display() {
  SDL_Init(SDL_INIT_VIDEO);
  SDL_CreateWindowAndRenderer("engine-test", 512, 512,
                              SDL_WINDOW_MAXIMIZED | SDL_WINDOW_OPENGL, &win,
                              &ren);
  SDL_SetRenderDrawColor(ren, 0, 0, 0, 0);
  SDL_RenderClear(ren);
  SDL_RenderPresent(ren);
  SDL_GetWindowSize(win, &screenw, &screenh);
}

bool display::issomewhatvisible(Vec3 a, Vec3 b, Vec3 c) { return true; };

SDL_FPoint display::displayconvert(Vec3 c) {
  Vec3 tpos = c - pos;
  // yaw
  float x1 = tpos.x * cos(yaw) - tpos.z * sin(yaw);
  float y1 = tpos.y;
  float z1 = tpos.x * sin(yaw) + tpos.z * cos(yaw);
  // pitch
  float x2 = x1;
  float y2 = y1 * cos(pitch) - z1 * sin(pitch);
  float z2 = y1 * sin(pitch) + z1 * cos(pitch);
  // there is no roll in ba sing se
  if (z2 <= 0.001f)
    return {-1, -1};
  float focal = (static_cast<float>(screenh) / 2) / tan(fov / 2);
  float sdx = (x2 / z2) * focal;
  float sdy = (y2 / z2) * focal;
  return {static_cast<float>(screenw) / 2 + sdx,
          static_cast<float>(screenh) / 2 - sdy};
}

static const std::vector<std::vector<int>> coords{
    {0, 1, 5, 0, 5, 4}, {1, 3, 7, 1, 7, 5}, {3, 2, 6, 3, 6, 7},
    {2, 0, 4, 2, 4, 6}, {4, 5, 7, 4, 7, 6}, {2, 1, 0, 2, 3, 1},
};

void display::update(std::vector<Object> *m) {
  std::vector<SDL_Vertex> fi;
  static std::vector<Vec3> tmp;
  static triangle t1;
  SDL_Vertex t2;

  int total = 0;
  // for all object
  for (Object &i : *m) {
    // could also pass the tmp directly
    tmp = i.getcords();
    // for all sides
    for (int j = 0; j < 6; ++j) {
      t1 = {tmp[coords[j][0]], tmp[coords[j][1]], tmp[coords[j][2]]};
      // if doesnt get culled
      if (issomewhatvisible(tmp[coords[j][0]], tmp[coords[j][1]],
                            tmp[coords[j][2]])) {
        // add sdl_vertex to fi
        for (int k = 0; k < 6; ++k) {
          // add all
          ++total;
          t2.position = displayconvert(tmp[coords[j][k]]);
          switch (k % 3) {
          case (0):
            t2.color = {1, 0, 0, 1};
            break;
          case (1):
            t2.color = {0, 1, 0, 1};
            break;
          case (2):
            t2.color = {0, 0, 1, 1};
            break;
          }
          fi.emplace_back(t2);
        }
      }
    }
  }

  SDL_SetRenderDrawColor(ren, 0, 0, 0, 0);
  SDL_RenderClear(ren);
  SDL_RenderGeometry(ren, NULL, fi.data(), total, NULL, 0);
  SDL_RenderPresent(ren);
}

bool display::events() {
  SDL_Event test;
  while (SDL_PollEvent(&test)) {
    switch (test.type) {
    case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
      return 1;
    case SDL_EVENT_MOUSE_MOTION:
      yaw = (test.motion.x * 2 / screenw - 1) * M_PI/2;
      pitch = -(test.motion.y * 2 / screenh - 1) * M_PI/2;
      break;
    case SDL_EVENT_KEY_DOWN:
      if (test.key.key == SDLK_ESCAPE) {
        return 1;
      }
      switch (test.key.key) {
      case (SDLK_M):
        SDL_WarpMouseInWindow(win, static_cast<float>(screenw) / 2,
                              static_cast<float>(screenh) / 2);
        break;
      case (SDLK_E):
        pos.z++;
        break;
      case (SDLK_Q):
        pos.z--;
        break;
      }
    }
  }
  return 0;
}