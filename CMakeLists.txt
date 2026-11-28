cmake_minimum_required(VERSION 4.3.0)
project(engine-test VERSION 0.1.0 LANGUAGES C CXX)

add_executable(engine-test src/main.cpp src/objects.cpp
    src/camera.cpp)
target_compile_features(engine-test PUBLIC cxx_std_23)
find_package(SDL3 REQUIRED CONFIG)
target_link_libraries(engine-test PRIVATE SDL3::SDL3)

