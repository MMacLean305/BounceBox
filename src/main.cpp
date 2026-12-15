#include <windows.h>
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
    HWND hwnd = CreatePopupWindow(hInstance);
    if(hwnd == nullptr){
        return 1;
    }
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    if (!StartMovement(hwnd)) {
        DestroyWindow(hwnd);
        return 1;
    }
    
    MSG msg = {};
    BOOL result;

    while ((result = GetMessageW(&msg, nullptr, 0, 0)) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (result == -1) {
        return 1;
    }

    return static_cast<int>(msg.wParam);
}