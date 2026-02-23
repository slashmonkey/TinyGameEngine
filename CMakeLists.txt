cmake_minimum_required(VERSION 3.29)
project(TinyGameEngine)

set(CMAKE_CXX_STANDARD 20)

include_directories("${CMAKE_CURRENT_SOURCE_DIR}/Dependencies/include")
add_library(glfw SHARED IMPORTED
        main.cpp)
SET_TARGET_PROPERTIES(glfw PROPERTIES IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/Dependencies/lib/libglfw.3.dylib")

add_executable(TinyGameEngine main.cpp)
target_link_libraries(TinyGameEngine glfw "-framework OpenGL")
