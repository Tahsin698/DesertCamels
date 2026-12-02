# Desert Camels

A 2D desert-at-sunset scene built with C++, OpenGL, and FreeGLUT. The scene
draws layered dunes, a sun and sky, pyramids, cacti, and a camel caravan using
OpenGL geometry primitives. The camels now walk in a continuous loop, with
animated legs and a gentle body bob.

## Requirements

- Windows
- Visual Studio Code with the Microsoft C/C++ extension
- MSYS2 UCRT64 GCC
- FreeGLUT installed in `C:\msys64\ucrt64`

The included VS Code build task links FreeGLUT, OpenGL, GLU, WinMM, and GDI.
If FreeGLUT is installed elsewhere, update the include and library paths in
`.vscode\tasks.json` and `.vscode\c_cpp_properties.json`.

## Build and run

1. Open this folder in VS Code.
2. Select **Terminal → Run Task → Build Desert Camels**, or press
   **Ctrl+Shift+B**.
3. Select **Terminal → Run Task → Run Desert Camels** to build and open the
   animated scene. Press **Esc** to close the window.

See [`Figure1_DesertCaravan.png`](Figure1_DesertCaravan.png) for a screenshot
of the output.
