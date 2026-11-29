#include "objects.hpp"

std::vector<Vec3> Object::getcords() {
  std::vector<Vec3> ret;
  for (int i = 0; i < 8; ++i) {
    Vec3 temp{x, y, z};
    if (i & 1)
      temp.x += lx;
    if (i & 2)
      temp.y += ly;
    if (i & 4)
      temp.z += lz;
    ret.emplace_back(temp);
  }
  return ret;
}

