#pragma once
#include <windows.h>

bool RegisterWindowClass(HINSTANCE hInstance);

HWND CreatePopupWindow(HINSTANCE hInstance);

LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT uMsg,
    WPARAM wParam,
    LPARAM lParam
);