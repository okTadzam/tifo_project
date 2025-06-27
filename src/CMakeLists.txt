cmake_minimum_required(VERSION 3.21.2)

project(TP1)

set(BINARY_NAME main)

target_sources(${BINARY_NAME} PUBLIC image.cpp image_io.cpp modify_image.cpp pattern_square.cpp)
