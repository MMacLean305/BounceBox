# BounceBox

This is a native Win32 application. For a standalone MSVC release executable,
build with the static C/C++ runtime:

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
```

The executable is produced at `build\Release\BounceBox.exe`. The static runtime
setting avoids requiring a separately installed Visual C++ Redistributable.
Windows system components such as `user32.dll` are still required, as is a
compatible Windows version and architecture.

With MinGW-w64 installed, build directly with:

```powershell
g++ -std=c++17 -O2 -static -mwindows -o BounceBox.exe src/main.cpp src/window.cpp src/movement.cpp src/keybind.cpp -luser32
```