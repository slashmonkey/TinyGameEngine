# TinyGameEngine - Project Information

## Build Commands

### Configure CMake
```bash
cmake -B build
```

### Build Project
```bash
cmake --build build
```

### Clean Build
```bash
cmake --build build --clean-first
```

### CLion Build Directory
```bash
cmake --build cmake-build-debug
```

## Project Structure

- `include/` - Header files (Shader.h, Camera.h)
- `src/` - Implementation files (Shader.cpp, Camera.cpp)
- `Dependencies/` - Third-party libraries
  - `include/` - Headers (GLFW, glad, glm, stb_image)
  - `lib/` - Static libraries (libglfw3.a)
  - `glad.c` - GLAD implementation
- `shaders/` - GLSL shader files
- `main.cpp` - Main application entry point

## Dependencies

- **GLFW** - Window and input handling
- **GLAD** - OpenGL function loader
- **GLM** - OpenGL Mathematics library
- **stb_image** - Image loading library

## Platform

- macOS with Xcode toolchain
- C++20 standard
- OpenGL 3.3 Core Profile
