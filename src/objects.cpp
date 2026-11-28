#include "objects.hpp"

std::vector<overtex> Object::getcords() {
  std::vector<overtex> ret;
  for (int i = 0; i < 8; ++i) {
    overtex temp{x, y, z};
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

