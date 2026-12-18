#include <windows.h>
#include "keybind.h"
#include "movement.h"
#include "window.h"

int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow
) {
    if (!RegisterWindowClass(hInstance)) {
        MessageBoxW(nullptr, L"Window class registration failed.", L"Error", MB_OK | MB_ICONERROR);

        return 1;
    }
    if (!InitializeImageSupport()) {
        MessageBoxW(nullptr, L"Embedded image resources could not be loaded.", L"Error", MB_OK | MB_ICONERROR);
        return 1;
    }
    if (!HasLoadedImages()) {
        MessageBoxW(
            nullptr,
            L"No images were embedded. Add supported files to the images folder and rebuild.",
            L"No images found",
            MB_OK | MB_ICONWARNING
        );
    }

    HWND hwnd = CreatePopupWindow(hInstance);
    if(hwnd == nullptr){
        ShutdownImageSupport();
        return 1;
    }
    if (!StartMovement(hwnd)) {
        DestroyWindow(hwnd);
        ShutdownImageSupport();
        return 1;
    }
    const bool closeKeybindRegistered = RegisterCloseKeybind(hwnd);
    const bool spawnKeybindRegistered = RegisterSpawnKeybind(hwnd);
    const bool killAllPopupKeybindRegistered = RegisterKillAllPopupKeybind(hwnd);
    const bool speedKeybindsRegistered = RegisterSpeedKeybinds(hwnd);
    const bool sizeKeybindsRegistered = RegisterSizeKeybinds(hwnd);
    if (!closeKeybindRegistered
        || !spawnKeybindRegistered
        || !killAllPopupKeybindRegistered
        || !speedKeybindsRegistered
        || !sizeKeybindsRegistered) {
        MessageBoxW(
            nullptr,
            L"Some global hotkeys are unavailable. The related shortcuts will work while this window is focused.",
            L"Hotkey registration failed",
            MB_OK | MB_ICONWARNING
        );
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);
    
    MSG msg = {};
    BOOL result;

    while ((result = GetMessageW(&msg, nullptr, 0, 0)) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    ShutdownImageSupport();

    if (result == -1) {
        return 1;
    }

    return static_cast<int>(msg.wParam);
}