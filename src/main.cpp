#include "camera.hpp"
#include "objects.hpp"
#include <iostream>
#include <unistd.h>

int main(int, char **) {
  std::cout << "Program started!\n";
  std::vector<Object> allobjects;
  allobjects.emplace_back(Object(15, 15, 15, 5, 5, 5));
  display camera;
  while (true) {
    camera.update(&allobjects);
    if(camera.events()) break;
    usleep(16000);
    // std::cout << '\n' << camera.yaw << ", " << camera.pitch;
  }

  return 0;
}