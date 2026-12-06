#include "camera.hpp"
#include <cmath>

display::display() {
  SDL_Init(SDL_INIT_VIDEO);
  SDL_CreateWindowAndRenderer("engine-test", 512, 512,
                              SDL_WINDOW_MAXIMIZED | SDL_WINDOW_OPENGL, &win,
                              &ren);
  SDL_SetRenderDrawColor(ren, 0, 0, 0, 0);
  SDL_RenderClear(ren);
  SDL_RenderPresent(ren);
  SDL_GetWindowSize(win, &screenw, &screenh);
  SDL_Surface *surf = SDL_LoadPNG("/home/aria/Downloads/cool.png");
  sus = SDL_CreateTextureFromSurface(ren, surf);
  SDL_DestroySurface(surf);
}

bool display::issomewhatvisible(Vec3 a, Vec3 b, Vec3 c) {
  Vec3 ab = a - b;
  Vec3 ac = a - c;
  Vec3 n = {(ab.y * ac.z) - (ab.z * ac.y), -(ab.x * ac.z) + (ab.z * ac.x),
            (ab.x * ac.y) - (ab.y * ac.x)};
  Vec3 v = pos - ((a + b + c) / 3.f);
  return 0 > v * n;
};

Vec3 display::displayconvert(Vec3 c) {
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
  //   if (z2 <= 0.001f)
  //     return {-1, -1};
  float focal = (static_cast<float>(screenh) / 2) / tan(fov / 2);
  float sdx = (x2 / z2) * focal;
  float sdy = (y2 / z2) * focal;
  return {static_cast<float>(screenw) / 2 + sdx,
          static_cast<float>(screenh) / 2 - sdy, z2};
}

static const std::vector<std::vector<int>> coords{
    {0, 1, 5, 0, 5, 4}, {1, 3, 7, 1, 7, 5}, {3, 2, 6, 3, 6, 7},
    {2, 0, 4, 2, 4, 6}, {4, 5, 7, 4, 7, 6}, {2, 3, 1, 2, 1, 0},
};
static const std::vector<SDL_FPoint> tex{{0, 1}, {1, 1}, {1, 0},
                                         {0, 1}, {1, 0}, {0, 0}};

void display::update(std::vector<Object> *m) {
  std::vector<SDL_Vertex> fi;
  static std::vector<Vec3> tmp;
  static triangle t1;
  SDL_Vertex t2;
  t2.color = {1, 1, 1, 1};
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
        // for (int k = 0; k < 6; ++k) {
        //   // add all
        //   ++total;
        //   t2.position = displayconvert(tmp[coords[j][k]]);
        //   t2.tex_coord = tex[k];
        //   fi.emplace_back(t2);
        // }
        int n{0}, k{0};
        Vec3 v0, v1, v2;
        v0 = displayconvert(tmp[coords[j][n++]]);
        v1 = displayconvert(tmp[coords[j][n++]]);
        v2 = displayconvert(tmp[coords[j][n++]]);
        //i think i found a bug(to be diagnosed)
        if ((v0.z < 0 || v1.z < 0 || v2.z < 0)) {
          total += 3;
          t2.position = {v0.x, v0.y};
          t2.tex_coord = tex[k++];
          fi.emplace_back(t2);
          t2.position = {v1.x, v1.y};
          t2.tex_coord = tex[k++];
          fi.emplace_back(t2);
          t2.position = {v2.x, v2.y};
          t2.tex_coord = tex[k++];
          fi.emplace_back(t2);
        }
        v0 = displayconvert(tmp[coords[j][n++]]);
        v1 = displayconvert(tmp[coords[j][n++]]);
        v2 = displayconvert(tmp[coords[j][n++]]);
        if (!(v0.z < 0 || v1.z < 0 || v2.z < 0)) {
          total += 3;
          t2.position = {v0.x, v0.y};
          t2.tex_coord = tex[k++];
          fi.emplace_back(t2);
          t2.position = {v1.x, v1.y};
          t2.tex_coord = tex[k++];
          fi.emplace_back(t2);
          t2.position = {v2.x, v2.y};
          t2.tex_coord = tex[k++];
          fi.emplace_back(t2);
        }
      }
    }
  }

  SDL_SetRenderDrawColor(ren, 0, 50, 0, 0);
  SDL_RenderClear(ren);
  SDL_RenderGeometry(ren, sus, fi.data(), total, NULL, 0);
  SDL_RenderPresent(ren);
}

bool display::events() {
  SDL_Event test;
  while (SDL_PollEvent(&test)) {
    switch (test.type) {
    case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
      return 1;
    case SDL_EVENT_MOUSE_MOTION:
      yaw = (test.motion.x * 2 / screenw - 1) * M_PI;
      pitch = -(test.motion.y * 2 / screenh - 1) * M_PI;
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
      case (SDLK_A):
        pos.y--;
        break;
      case (SDLK_D):
        pos.y++;
        break;
      case (SDLK_W):
        pos.x++;
        break;
      case (SDLK_S):
        pos.x--;
        break;
      case (SDLK_Q):
        pos.z--;
        break;
      }
    }
  }
  return 0;
}