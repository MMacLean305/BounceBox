#pragma once
#include <windows.h>

bool RegisterWindowClass(HINSTANCE hInstance);

HWND CreatePopupWindow(HINSTANCE hInstance);
bool SpawnAdditionalPopup(HWND hwnd);
void CloseAllPopupWindows();

LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT uMsg,
    WPARAM wParam,
    LPARAM lParam
);