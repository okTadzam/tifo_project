cmake_minimum_required(VERSION 3.21.2)

project(PROJET_TIFO)

set(BINARY_NAME main)

find_package( OpenCV REQUIRED )
include_directories( ${OpenCV_INCLUDE_DIRS} )

add_executable(${BINARY_NAME} main.cc)

target_compile_options(${BINARY_NAME} PRIVATE -Wall -Wextra -Werror -pedantic -std=c++20 -Wold-style-cast)
target_include_directories(${BINARY_NAME} PUBLIC src)
target_link_libraries(main PRIVATE ${OpenCV_LIBS} )
add_subdirectory(src)
