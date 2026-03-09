cmake_minimum_required(VERSION 3.22)
project(Penrose_Triangle)

set(CMAKE_CXX_STANDARD 14)

link_directories("D:/OpenGL/GLFW/lib-mingw-w64")
include_directories("D:/OpenGL/GLFW/include")
include_directories("D:/OpenGL/GLAD/include")
include_directories("D:/OpenGL/GLM")

set(CMAKE_EXE_LINKER_FLAGS "-static")
add_executable(Penrose_Triangle main.cpp D:/OpenGL/glad/src/glad.c)
target_link_libraries(Penrose_Triangle glfw3)

