# Cosmo

Fly over procedural terrain that wraps in both directions.

## Build and run on Windows x64

Install Visual Studio 2022 with **Desktop development with C++** and CMake 3.24 or newer. The renderer requires an OpenGL 4.5 graphics driver.

Run these commands in PowerShell from the repository root. The first configure downloads SFML 2.6.2. GLEW and GLM are included.

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --target CosmoLib --parallel
.\build\Release\CosmoLib.exe
```

Keep `assets/shader` in the checkout. Reconfigure and rebuild if you move the project.

**Controls** — Drag with the left mouse button to look around. Use **WASD** to fly, **E/Q** to rise or descend, **Left Shift** to speed up, and **Esc** to exit.
