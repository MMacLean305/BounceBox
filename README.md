# BounceBox

BounceBox is a native Windows application that displays image-based popup
windows which bounce around the desktop. It is built with C++17 and the Win32
API, and can create additional popups, change movement speed and window size,
and close individual or all popup windows.

Images are embedded directly into the executable at build time, so the finished
application does not require an external `images` folder or separate image files.

## Features

- Multiple topmost image popup windows
- Randomized initial popup positions
- Screen-edge collision and bouncing movement
- Adjustable movement speed
- Adjustable popup window size
- Global hotkeys for popup management
- Automatic image scaling to fit each window
- Static runtime builds for easy distribution

## Supported Images

Place supported image files in the `images` folder before building:

- `.bmp`
- `.gif`
- `.jpg`
- `.jpeg`
- `.png`
- `.tif`
- `.tiff`

CMake discovers the files during configuration and embeds them as Win32
resources. The application assigns images to popup windows in filename-sorted
order, cycling through the available images as popups are spawned.

If no supported images are found, BounceBox shows a startup warning and opens
with an informational placeholder in each window.

## Controls

| Action | Shortcut |
|---|---|
| Close the focused popup | `Esc` |
| Close a popup | `Ctrl+Alt+Q` |
| Close all popups | `Ctrl+Alt+Shift+Q` |
| Spawn another popup | `Ctrl+Shift+A` |
| Increase movement speed | `Ctrl+Alt+Up` |
| Decrease movement speed | `Ctrl+Alt+Down` |
| Increase window size | `Ctrl+Alt+Shift+Plus` or `Ctrl+Alt+Numpad+` |
| Decrease window size | `Ctrl+Alt+Minus` or `Ctrl+Alt+Numpad-` |

Some shortcut combinations use Windows global hotkey registration. If a global
hotkey is unavailable because another application is using it, BounceBox falls
back to working while the popup window is focused.

The movement speed range is 1 through 20, and popup dimensions are constrained
by the available screen size. The minimum popup size is 150 by 100 pixels.

## Requirements

- Windows
- CMake 3.16 or newer
- A C++17-capable Windows compiler
- Visual Studio/MSVC or MinGW-w64

The release executable uses Windows system libraries including `user32.dll`,
`gdi32.dll`, `gdiplus.dll`, and `ole32.dll`.

## Building with MSVC

Configure the project for a 64-bit Visual Studio build:

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
```

The executable is created at:

```text
build\Release\BounceBox.exe
```

The CMake configuration uses the static C/C++ runtime for MSVC builds. This
avoids requiring a separately installed Visual C++ Redistributable.

## Building with MinGW-w64

Install CMake and MinGW-w64, then configure and build with the MinGW Makefiles
generator:

```powershell
cmake -S . -B build-mingw -G "MinGW Makefiles"
cmake --build build-mingw --config Release
```

The MinGW build links statically to avoid runtime DLL dependencies. The
executable is normally created at:

```text
build-mingw\BounceBox.exe
```

## Running

1. Place image files in `images`.
2. Configure and build the project.
3. Run `BounceBox.exe`.
4. Use the hotkeys above to manage the popup windows.
5. Closing the final popup exits the application.

No runtime image folder is required after the build: supported images are
stored in the executable and loaded from its resources.

## Project Structure

```text
.
|-- CMakeLists.txt       CMake build and image resource configuration
|-- README.md
|-- images/              Source images embedded during the build
`-- src/
    |-- main.cpp         Application startup and message loop
    |-- window.cpp       Win32 window and image rendering
    |-- window.h
    |-- movement.cpp     Popup movement and edge collision
    |-- movement.h
    |-- keybind.cpp      Keyboard and global hotkey handling
    `-- keybind.h
```

## Troubleshooting

### No images appear

- Confirm that at least one supported image is present in `images`.
- Re-run CMake configuration after adding or removing images.
- Rebuild the executable in Release or Debug mode.

### A shortcut does not work

Another application may already be registered for the same Windows global
hotkey. Close or reconfigure the conflicting application and restart BounceBox.

### Visual C++ runtime error

Use the MSVC Release build, which is configured for the static C/C++ runtime.
Confirm that the executable came from `build\Release\BounceBox.exe` rather than
running an outdated build from another location.