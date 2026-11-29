#include "camera.hpp"
#include "objects.hpp"
#include <iostream>
#include <unistd.h>

int main(int, char **) {
  std::cout << "Program started!\n";
  std::vector<Object> allobjects;
  allobjects.emplace_back(Object(10, 10, 10, 10, 10, 10));
  display camera;
  while (true) {
    camera.update(&allobjects);
    if(camera.events()) break;
    usleep(16);
    // std::cout << '\n' << camera.yaw << ", " << camera.pitch;
  }

  return 0;
}