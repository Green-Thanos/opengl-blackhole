# Setup Guide

## Quick Start

### 1. Install Dependencies

#### Linux (Ubuntu/Debian)
```bash
sudo apt-get update
sudo apt-get install cmake libglfw3-dev libgl1-mesa-dev libglu1-mesa-dev
```

#### Linux (Fedora)
```bash
sudo dnf install cmake glfw-devel mesa-libGL-devel
```

#### macOS
```bash
brew install cmake glfw
```

#### Windows
- Install [CMake](https://cmake.org/download/)
- Install [GLFW](https://www.glfw.org/download.html) or use vcpkg:
  ```bash
  vcpkg install glfw3
  ```

### 2. Get GLM (Header-only library)

GLM will be automatically cloned by CMake, or you can do it manually:

```bash
git clone --depth 1 https://github.com/g-truc/glm.git third_party/glm
```

### 3. Get GLAD (OpenGL Loader)

GLAD is required to load OpenGL functions. Follow these steps:

1. Go to https://glad.dav1d.de/
2. Configure:
   - **Language**: C/C++
   - **Specification**: OpenGL
   - **API gl**: Version 3.3
   - **Profile**: Core
   - **Generate a loader**: ✓ (checked)
3. Click "Generate"
4. Download the ZIP file
5. Extract:
   - `include/glad/glad.h` → `include/glad/glad.h`
   - `include/KHR/khrplatform.h` → `include/KHR/khrplatform.h`
   - `src/glad.c` → `src/glad.c`

**Alternative (using wget/curl):**

```bash
# Create directories
mkdir -p include/glad include/KHR src

# Download GLAD (example - replace URL with your generated one)
# Or use the online generator and extract manually
```

### 4. Build the Project

```bash
mkdir build
cd build
cmake ..
make
```

### 5. Run

```bash
./BlackHoleSimulation
```

## Troubleshooting

### GLFW Not Found
- **Linux**: Install `libglfw3-dev` or `glfw-devel`
- **macOS**: `brew install glfw`
- **Windows**: Download from glfw.org or use vcpkg

### GLAD Not Found
- Make sure you've downloaded GLAD from https://glad.dav1d.de/
- Check that files are in the correct locations:
  - `include/glad/glad.h`
  - `include/KHR/khrplatform.h`
  - `src/glad.c`

### OpenGL Errors
- Make sure your graphics drivers are up to date
- Check OpenGL version: `glxinfo | grep "OpenGL version"` (Linux)
- Minimum required: OpenGL 3.3

### Shader Compilation Errors
- Make sure `shaders/` directory is copied to build directory
- Check that shader files exist: `shaders/raytrace.vert` and `shaders/raytrace.frag`

## Directory Structure After Setup

```
blackhole/
├── CMakeLists.txt
├── include/
│   ├── glad/
│   │   └── glad.h
│   ├── KHR/
│   │   └── khrplatform.h
│   ├── BlackHole.h
│   ├── RayTracer.h
│   ├── Renderer.h
│   ├── Camera.h
│   └── Shader.h
├── src/
│   ├── glad.c
│   ├── main.cpp
│   ├── BlackHole.cpp
│   ├── RayTracer.cpp
│   ├── Renderer.cpp
│   ├── Camera.cpp
│   └── Shader.cpp
├── shaders/
│   ├── raytrace.vert
│   └── raytrace.frag
└── third_party/
    └── glm/
        └── ...
```

## Performance Tips

1. **Start with lower resolution**: The default is 1280x720. For better performance, modify `main.cpp` to use 640x480 initially.

2. **Adjust max steps**: In `RayTracer.cpp`, reduce `maxSteps` from 128 to 64 for faster rendering (slight quality loss).

3. **Disable vsync**: Some systems have vsync enabled by default, which caps FPS.

4. **Use dedicated GPU**: If you have both integrated and dedicated graphics, make sure the application uses the dedicated GPU.


