cmake_minimum_required(VERSION 3.21.2)

project(PROJET_TIFO)

set(BINARY_NAME main)

find_package(GTK2 2.6 REQUIRED gtk)
include_directories(${GTK2_INCLUDE_DIRS})
find_package( OpenCV REQUIRED )
include_directories( ${OpenCV_INCLUDE_DIRS} )

#find_package(PkgConfig REQUIRED)
#pkg_check_modules(GTK4 REQUIRED IMPORTED_TARGET gtk4)
#find_package( GTK2 )
#find_package(GTK2 REQUIRED COMPONENTS gtk)

add_executable(${BINARY_NAME} main.cc)

target_compile_options(${BINARY_NAME} PRIVATE -Wall -Wextra -Werror -pedantic -std=c++20 -Wold-style-cast)
target_include_directories(${BINARY_NAME} PUBLIC src)
#target_link_libraries(main PRIVATE ${OpenCV_LIBS} PRIVATE PkgConfig::GTK4)
target_link_libraries(main PRIVATE ${GTK2_LIBRARIES} PRIVATE ${OpenCV_LIBS})
add_subdirectory(src)
