#include "window.h"
#include "movement.h"

bool RegisterWindowClass(HINSTANCE hInstance) {
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"DVD Window";
    wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    wc.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    return RegisterClassExW(&wc) != 0;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_TIMER:
            if (wParam == 1) {
                UpdateMovement(hwnd);
                return 0;
            }
            break;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

HWND CreatePopupWindow(HINSTANCE hInstance){
    return CreateWindowExW(
        WS_EX_TOPMOST,
        L"DVD Window",
        L"DVD Window",
        WS_CAPTION | WS_SYSMENU,
        100,
        100,
        300,
        200,
        nullptr,
        nullptr,
        hInstance,
        nullptr
    );
}

