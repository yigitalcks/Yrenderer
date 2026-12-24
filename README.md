# Yrenderer

A real-time 3D renderer written in C++17 and OpenGL, built to learn graphics programming.

![Screenshot](docs/screenshot.png)

It renders textured cubes with GLSL shaders, directional diffuse lighting, texture arrays and a free-fly camera. GLFW is used for windowing and input, and GLM for math.

## Build

Requires CMake, Ninja, a C++17 compiler and OpenGL 4.6.

```sh
git clone --recursive https://github.com/yigitalcks/Yrenderer.git
cd Yrenderer
cmake --preset release
cmake --build --preset release
./build/release/renderer
```

Run it from the project root so that the shaders and textures can be found.

## Controls

- `WASD` to move, `Space` / `Left Ctrl` to go up and down
- Mouse to look around, scroll to zoom
- `Esc` to quit
