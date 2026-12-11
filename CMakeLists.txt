cmake_minimum_required(VERSION 3.26)
project(Snake LANGUAGES CXX)

add_executable(snake src/main.cpp src/plateau.cpp src/Snake.cpp src/position.cpp)


target_compile_features(snake PRIVATE cxx_std_20)