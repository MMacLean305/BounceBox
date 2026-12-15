#include "window.h"
#include "movement.h"
#include "keybind.h"

static int popupWindowCount = 0;

bool RegisterWindowClass(HINSTANCE hInstance) {
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"Bouncing Window";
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
        case WM_KEYDOWN:
        case WM_SYSKEYDOWN:
            if (HandleKeybind(hwnd, wParam)) {
                return 0;
            }
            break;
        case WM_HOTKEY:
            if (HandleCloseHotkey(hwnd, wParam, lParam)) {
                return 0;
            }
            if (HandleSpawnHotkey(hwnd, wParam)) {
                return 0;
            }
            if (HandleKillAllPopupHotkey(wParam)) {
                return 0;
            }
            if (HandleSpeedHotkey(wParam)) {
                return 0;
            }
            if (HandleSizeHotkey(hwnd, wParam)) {
                return 0;
            }
            break;
        case WM_DESTROY:
            StopMovement(hwnd);
            UnregisterCloseKeybind(hwnd);
            UnregisterSpawnKeybind(hwnd);
            UnregisterKillAllPopupKeybind(hwnd);
            UnregisterSpeedKeybinds(hwnd);
            UnregisterSizeKeybinds(hwnd);
            if (--popupWindowCount == 0) {
                PostQuitMessage(0);
            }
            return 0;
    }

    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

HWND CreatePopupWindow(HINSTANCE hInstance){
    HWND hwnd = CreateWindowExW(
        WS_EX_TOPMOST,
        L"Bouncing Window",
        L"Bouncing Window",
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
    if (hwnd != nullptr) {
        ++popupWindowCount;
    }
    return hwnd;
}

bool SpawnAdditionalPopup(HWND referenceWindow) {
    HINSTANCE hInstance = reinterpret_cast<HINSTANCE>(
        GetWindowLongPtrW(referenceWindow, GWLP_HINSTANCE)
    );
    HWND hwnd = CreatePopupWindow(hInstance);
    if (hwnd == nullptr) {
        MessageBoxW(nullptr, L"Could not create another window.", L"Error", MB_OK | MB_ICONERROR);
        return false;
    }

    if (!StartMovement(hwnd)) {
        DestroyWindow(hwnd);
        MessageBoxW(nullptr, L"Could not start movement for the new window.", L"Error", MB_OK | MB_ICONERROR);
        return false;
    }

    RegisterCloseKeybind(hwnd);
    RegisterSpawnKeybind(hwnd);
    RegisterKillAllPopupKeybind(hwnd);
    RegisterSpeedKeybinds(hwnd);
    RegisterSizeKeybinds(hwnd);

    ShowWindow(hwnd, SW_SHOWNORMAL);
    UpdateWindow(hwnd);
    return true;
}

static BOOL CALLBACK PostCloseToPopup(HWND hwnd, LPARAM) {
    wchar_t className[64] = {};
    const int classNameLength = GetClassNameW(
        hwnd,
        className,
        static_cast<int>(sizeof(className) / sizeof(className[0]))
    );
    if (classNameLength > 0 && lstrcmpW(className, L"Bouncing Window") == 0) {
        PostMessageW(hwnd, WM_CLOSE, 0, 0);
    }
    return TRUE;
}

void CloseAllPopupWindows() {
    EnumThreadWindows(GetCurrentThreadId(), PostCloseToPopup, 0);
}

