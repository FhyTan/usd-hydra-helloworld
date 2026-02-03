# OpenUSD Hydra Hello World

A minimal demonstration project showcasing how to render USD files using OpenUSD's Hydra rendering engine. This project provides two example implementations using different UI frameworks: GLFW and Qt6.

![image](image.png)

## Overview

This is a "hello world" level demo that demonstrates the simplest way to:

- Load a USD stage using OpenUSD
- Initialize the Hydra rendering engine
- Render the USD scene to the screen

The project uses minimal code to illustrate these core concepts, making it an excellent starting point for understanding OpenUSD Hydra integration.

## Project Structure

```
usd-hydra-helloworld/
├── glfw/               # GLFW + OpenGL implementation
├── qt/                 # Qt6 implementation
├── display.usda        # USD scene file (simple geometry, lights, camera)
├── CMakeLists.txt      # Root CMake configuration
├── vcpkg.json          # Dependency specification for vcpkg
└── README.md           # This file
```

## Prerequisites

### Required Software

- **OpenUSD**: Must be installed on your system
- **Qt6**: Required for the Qt example (optional if only running GLFW version)
- **CMake**: Version 3.16 or higher
- **C++ Compiler**: Supporting C++17 standard

### Dependencies via vcpkg

The following packages are managed through vcpkg and specified in `vcpkg.json`:

- `opengl` - OpenGL API
- `glfw3` - Window and input handling (GLFW example)
- `glad` - GL loader (version 4.5)

These are automatically installed when building with vcpkg integration.

## Building

### Using CMake with vcpkg

1. **Install OpenUSD** (system-wide)
   - Download from [OpenUSD releases](https://github.com/PixarAnimationStudios/USD/releases)
   - Follow the installation instructions for your platform

2. **Install Qt6** (if building Qt example)
   - Download from [Qt official site](https://www.qt.io/download) or install via package manager
   - Ensure Qt6 CMake modules are in the system path

3. **Build the project**

   ```bash
   mkdir build
   cd build
   cmake .. -DCMAKE_TOOLCHAIN_FILE="<path-to-vcpkg>/scripts/buildsystems/cmake/vcpkg.cmake"
   cmake --build .
   ```

## Implementation Details

### GLFW Implementation (`glfw/main.cpp`)

- Creates an OpenGL 4.5 context with GLFW
- Uses GLAD for OpenGL function loading
- Initializes UsdImagingGLEngine for rendering
- Sets the camera path to the predefined camera in the USD scene
- Renders in a loop until window closure

### Qt Implementation (`qt/StageViewWindow.*`)

- Extends `QOpenGLWindow` for Qt integration
- Initializes OpenGL functions via Qt
- Implements three key methods:
  - `initializeGL()`: Sets up the Hydra engine and loads the USD stage
  - `resizeGL()`: Updates viewport when window is resized
  - `paintGL()`: Renders the USD scene each frame
- Includes optional OpenGL debug logging (commented out by default)

## Further Reading

- [OpenUSD Documentation](https://openusd.org/)
- [UsdImagingGLEngine Class Reference](https://openusd.org/release/api/class_usd_imaging_g_l_engine.html)

## License

This is a demonstration project for learning purposes.
