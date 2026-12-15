#include "movement.h"
#include <cstdlib>
static int x = 100;
static int y = 100;
static int dx = 4;
static int dy = 4;

bool StartMovement(HWND hwnd){
    UINT_PTR timerId = SetTimer(hwnd, 1, 16, nullptr);
    if(!timerId){
        return false;
    }
    return true;
}

void UpdateMovement(HWND hwnd) {
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);

    RECT rect = {};

    if (!GetWindowRect(hwnd, &rect)) {
        return;
    }

    int windowWidth = rect.right - rect.left;
    int windowHeight = rect.bottom - rect.top;

    int maxX = screenWidth - windowWidth;
    int maxY = screenHeight - windowHeight;

    x += dx;
    y += dy;

    if (x <= 0) {
        x = 0;
        dx = std::abs(dx);
    }
    else if (x >= maxX) {
        x = maxX;
        dx = -std::abs(dx);
    }

    if (y <= 0) {
        y = 0;
        dy = std::abs(dy);
    }
    else if (y >= maxY) {
        y = maxY;
        dy = -std::abs(dy);
    }

    SetWindowPos(
        hwnd,
        nullptr,
        x,
        y,
        0,
        0,
        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE
    );
}

void StopMovement(HWND hwnd){
    KillTimer(hwnd, 1);
}