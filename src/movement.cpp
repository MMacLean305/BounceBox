#include "movement.h"
#include <cstdlib>
#include <random>
#include <unordered_map>

struct MovementState {
    int x;
    int y;
    int dx;
    int dy;
};

static std::unordered_map<HWND, MovementState> movementStates;
static int speed = 4;

void AdjustMovementSpeed(int adjustment) {
    const int newSpeed = speed + adjustment;
    if (newSpeed < 1 || newSpeed > 20) {
        return;
    }

    speed = newSpeed;
    for (auto& entry : movementStates) {
        MovementState& state = entry.second;
        state.dx = state.dx < 0 ? -speed : speed;
        state.dy = state.dy < 0 ? -speed : speed;
    }
}

bool StartMovement(HWND hwnd) {
    RECT rect = {};
    if (!GetWindowRect(hwnd, &rect)) {
        return false;
    }

    int availableX = GetSystemMetrics(SM_CXSCREEN) - (rect.right - rect.left);
    int availableY = GetSystemMetrics(SM_CYSCREEN) - (rect.bottom - rect.top);
    int maxX = availableX > 0 ? availableX : 0;
    int maxY = availableY > 0 ? availableY : 0;

    static std::mt19937 generator{ std::random_device{}() };
    std::uniform_int_distribution<int> xDistribution(0, maxX);
    std::uniform_int_distribution<int> yDistribution(0, maxY);
    MovementState state = {
        xDistribution(generator),
        yDistribution(generator),
        speed,
        speed
    };

    if (!SetWindowPos(
        hwnd,
        nullptr,
        state.x,
        state.y,
        0,
        0,
        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE
    )) {
        return false;
    }

    movementStates[hwnd] = state;
    UINT_PTR timerId = SetTimer(hwnd, 1, 16, nullptr);
    if(!timerId){
        movementStates.erase(hwnd);
        return false;
    }
    return true;
}

void UpdateMovement(HWND hwnd) {
    auto stateEntry = movementStates.find(hwnd);
    if (stateEntry == movementStates.end()) {
        return;
    }
    MovementState& state = stateEntry->second;

    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);

    RECT rect = {};

    if (!GetWindowRect(hwnd, &rect)) {
        return;
    }

    int windowWidth = rect.right - rect.left;
    int windowHeight = rect.bottom - rect.top;

    int maxX = screenWidth > windowWidth ? screenWidth - windowWidth : 0;
    int maxY = screenHeight > windowHeight ? screenHeight - windowHeight : 0;

    state.x += state.dx;
    state.y += state.dy;

    if (state.x <= 0) {
        state.x = 0;
        state.dx = std::abs(state.dx);
    }
    else if (state.x >= maxX) {
        state.x = maxX;
        state.dx = -std::abs(state.dx);
    }

    if (state.y <= 0) {
        state.y = 0;
        state.dy = std::abs(state.dy);
    }
    else if (state.y >= maxY) {
        state.y = maxY;
        state.dy = -std::abs(state.dy);
    }

    SetWindowPos(
        hwnd,
        nullptr,
        state.x,
        state.y,
        0,
        0,
        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE
    );
}

void StopMovement(HWND hwnd){
    KillTimer(hwnd, 1);
    movementStates.erase(hwnd);
}