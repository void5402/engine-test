#pragma once
#include <vector>
// idea-1: using allocated buffers for data transportation

struct Vec3 {
  float x, y, z = 0;
  Vec3 operator-(const Vec3 &b){
    return {x-b.x,y-b.y,z-b.z};
  }
  Vec3 operator+(const Vec3 &b){
    return {x+b.x,y+b.y,z+b.z};
  }
  Vec3 operator/(const float &d){
    return {x/d,y/d,z/d};
  }
  float operator*(const Vec3 &b){
    return (x*b.x) + (y*b.y) + (z*b.z);
  }
};

class Object {
private:
public:
  // one repersents a vertex, the other repersents the edge lenghts
  // could also store all 8 vertexes for rotation or just add a rotation degree
  float x, y, z = 0;
  float lx, ly, lz = 0;

  // returns all the 8 vertexes
  std::vector<Vec3> getcords();
  // misc
  Object();
  Object(float x, float y, float z, float lx, float ly, float lz)
      : x(x), y(y), z(z), lx(lx), ly(ly), lz(lz) {};
};