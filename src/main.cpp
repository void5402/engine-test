#include "camera.hpp"
#include "objects.hpp"
#include <iostream>
#include <unistd.h>

int main(int, char **) {
  std::cout << "Program started!\n";
  std::vector<Object> allobjects;
  allobjects.emplace_back(Object(0, 0, 0, 10, 10, 10));
  display camera;
  while (true) {
    camera.update(&allobjects);
    usleep(16);
  }

  return 0;
}