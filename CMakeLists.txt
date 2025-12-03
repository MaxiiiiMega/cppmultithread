cmake_minimum_required(VERSION 4.2.0)
project(learn)

add_executable(learn src/main.cpp)

target_compile_features(learn PUBLIC cxx_std_23)