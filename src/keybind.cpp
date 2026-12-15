#include "keybind.h"
#include "movement.h"
#include "window.h"

static HWND speedHotkeyWindow = nullptr;
static HWND sizeHotkeyWindow = nullptr;
static HWND closeHotkeyWindow = nullptr;
static HWND spawnHotkeyWindow = nullptr;
static HWND killAllPopupHotkeyWindow = nullptr;

static void UnregisterSizeHotkeyIds(HWND hwnd) {
    UnregisterHotKey(hwnd, IncreaseSizeHotkeyId);
    UnregisterHotKey(hwnd, DecreaseSizeHotkeyId);
    UnregisterHotKey(hwnd, NumpadIncreaseSizeHotkeyId);
    UnregisterHotKey(hwnd, NumpadDecreaseSizeHotkeyId);
}

static void AdjustWindowSize(HWND hwnd, int adjustment) {
    RECT rect = {};
    if (!GetWindowRect(hwnd, &rect)) {
        return;
    }

    const int minWidth = 150;
    const int minHeight = 100;
    const int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    const int screenHeight = GetSystemMetrics(SM_CYSCREEN);
    const int currentWidth = rect.right - rect.left;
    const int currentHeight = rect.bottom - rect.top;
    int width = currentWidth + adjustment;
    int height = currentHeight + adjustment;

    if (width < minWidth) {
        width = minWidth;
    }
    if (height < minHeight) {
        height = minHeight;
    }
    if (width > screenWidth) {
        width = screenWidth;
    }
    if (height > screenHeight) {
        height = screenHeight;
    }

    SetWindowPos(
        hwnd,
        nullptr,
        rect.left,
        rect.top,
        width,
        height,
        SWP_NOZORDER | SWP_NOACTIVATE
    );
}

bool RegisterCloseKeybind(HWND hwnd) {
    if (closeHotkeyWindow != nullptr && closeHotkeyWindow != hwnd) {
        return false;
    }
    if (closeHotkeyWindow == hwnd) {
        return true;
    }

    if (RegisterHotKey(
        hwnd,
        ModifiedCloseHotkeyId,
        SpeedModifierKeybind,
        ModifiedCloseKeybind
    )) {
        closeHotkeyWindow = hwnd;
        return true;
    }
    return false;
}

void UnregisterCloseKeybind(HWND hwnd) {
    if (closeHotkeyWindow == hwnd) {
        UnregisterHotKey(hwnd, ModifiedCloseHotkeyId);
        closeHotkeyWindow = nullptr;
    }
}

bool RegisterSpawnKeybind(HWND hwnd) {
    if (spawnHotkeyWindow != nullptr && spawnHotkeyWindow != hwnd) {
        return false;
    }
    if (spawnHotkeyWindow == hwnd) {
        return true;
    }

    if (RegisterHotKey(hwnd, SpawnPopupHotkeyId, SpawnPopupModifierKeybind, SpawnPopupKeybind)) {
        spawnHotkeyWindow = hwnd;
        return true;
    }
    return false;
}

void UnregisterSpawnKeybind(HWND hwnd) {
    if (spawnHotkeyWindow == hwnd) {
        UnregisterHotKey(hwnd, SpawnPopupHotkeyId);
        spawnHotkeyWindow = nullptr;
    }
}

bool RegisterKillAllPopupKeybind(HWND hwnd) {
    if (killAllPopupHotkeyWindow != nullptr && killAllPopupHotkeyWindow != hwnd) {
        return false;
    }
    if (killAllPopupHotkeyWindow == hwnd) {
        return true;
    }

    if (RegisterHotKey(hwnd, KillAllPopupHotkeyId, KillAllPopupModifierKeybind, ModifiedCloseKeybind)) {
        killAllPopupHotkeyWindow = hwnd;
        return true;
    }
    return false;
}

void UnregisterKillAllPopupKeybind(HWND hwnd) {
    if (killAllPopupHotkeyWindow == hwnd) {
        UnregisterHotKey(hwnd, KillAllPopupHotkeyId);
        killAllPopupHotkeyWindow = nullptr;
    }
}

bool RegisterSpeedKeybinds(HWND hwnd) {
    if (speedHotkeyWindow != nullptr && speedHotkeyWindow != hwnd) {
        return false;
    }
    if (speedHotkeyWindow == hwnd) {
        return true;
    }

    if (!RegisterHotKey(hwnd, IncreaseSpeedHotkeyId, SpeedModifierKeybind, IncreaseSpeedKeybind)) {
        return false;
    }

    if (!RegisterHotKey(hwnd, DecreaseSpeedHotkeyId, SpeedModifierKeybind, DecreaseSpeedKeybind)) {
        UnregisterHotKey(hwnd, IncreaseSpeedHotkeyId);
        return false;
    }

    speedHotkeyWindow = hwnd;
    return true;
}

void UnregisterSpeedKeybinds(HWND hwnd) {
    if (speedHotkeyWindow == hwnd) {
        UnregisterHotKey(hwnd, IncreaseSpeedHotkeyId);
        UnregisterHotKey(hwnd, DecreaseSpeedHotkeyId);
        speedHotkeyWindow = nullptr;
    }
}

bool RegisterSizeKeybinds(HWND hwnd) {
    if (sizeHotkeyWindow != nullptr && sizeHotkeyWindow != hwnd) {
        return false;
    }
    if (sizeHotkeyWindow == hwnd) {
        return true;
    }

    if (!RegisterHotKey(hwnd, IncreaseSizeHotkeyId, MainPlusModifierKeybind, IncreaseSizeKeybind)) {
        return false;
    }
    if (!RegisterHotKey(hwnd, DecreaseSizeHotkeyId, SpeedModifierKeybind, DecreaseSizeKeybind)) {
        UnregisterSizeHotkeyIds(hwnd);
        return false;
    }
    if (!RegisterHotKey(hwnd, NumpadIncreaseSizeHotkeyId, SpeedModifierKeybind, NumpadIncreaseSizeKeybind)) {
        UnregisterSizeHotkeyIds(hwnd);
        return false;
    }
    if (!RegisterHotKey(hwnd, NumpadDecreaseSizeHotkeyId, SpeedModifierKeybind, NumpadDecreaseSizeKeybind)) {
        UnregisterSizeHotkeyIds(hwnd);
        return false;
    }

    sizeHotkeyWindow = hwnd;
    return true;
}

void UnregisterSizeKeybinds(HWND hwnd) {
    if (sizeHotkeyWindow == hwnd) {
        UnregisterSizeHotkeyIds(hwnd);
        sizeHotkeyWindow = nullptr;
    }
}

bool HandleKeybind(HWND hwnd, WPARAM key) {
    if (key == CloseKeybind) {
        DestroyWindow(hwnd);
        return true;
    }

    const bool controlPressed = (GetKeyState(SpeedControlModifierKey) & 0x8000) != 0;
    const bool altPressed = (GetKeyState(SpeedAltModifierKey) & 0x8000) != 0;
    const bool shiftPressed = (GetKeyState(VK_SHIFT) & 0x8000) != 0;

    if (hwnd != spawnHotkeyWindow
        && key == SpawnPopupKeybind
        && controlPressed
        && shiftPressed) {
        SpawnAdditionalPopup(hwnd);
        return true;
    }

    if (hwnd != killAllPopupHotkeyWindow
        && key == ModifiedCloseKeybind
        && controlPressed
        && altPressed
        && shiftPressed) {
        CloseAllPopupWindows();
        return true;
    }

    if (hwnd != closeHotkeyWindow
        && key == ModifiedCloseKeybind
        && controlPressed
        && altPressed
        && !shiftPressed) {
        DestroyWindow(hwnd);
        return true;
    }

    if (hwnd != speedHotkeyWindow && controlPressed && altPressed) {
        if (key == IncreaseSpeedKeybind) {
            AdjustMovementSpeed(1);
            return true;
        }
        if (key == DecreaseSpeedKeybind) {
            AdjustMovementSpeed(-1);
            return true;
        }
    }

    if (hwnd != sizeHotkeyWindow && controlPressed && altPressed) {
        if ((key == IncreaseSizeKeybind && (GetKeyState(VK_SHIFT) & 0x8000) != 0)
            || key == NumpadIncreaseSizeKeybind) {
            AdjustWindowSize(hwnd, 40);
            return true;
        }
        if (key == DecreaseSizeKeybind || key == NumpadDecreaseSizeKeybind) {
            AdjustWindowSize(hwnd, -40);
            return true;
        }
    }

    return false;
}

bool HandleCloseHotkey(HWND hwnd, WPARAM hotkeyId, LPARAM keyData) {
    if (hotkeyId == ModifiedCloseHotkeyId) {
        if ((LOWORD(keyData) & MOD_SHIFT) != 0) {
            CloseAllPopupWindows();
        }
        else {
            DestroyWindow(hwnd);
        }
        return true;
    }
    return false;
}

bool HandleSpawnHotkey(HWND hwnd, WPARAM hotkeyId) {
    if (hotkeyId == SpawnPopupHotkeyId) {
        SpawnAdditionalPopup(hwnd);
        return true;
    }
    return false;
}

bool HandleKillAllPopupHotkey(WPARAM hotkeyId) {
    if (hotkeyId == KillAllPopupHotkeyId) {
        CloseAllPopupWindows();
        return true;
    }
    return false;
}

bool HandleSpeedHotkey(WPARAM hotkeyId) {
    if (hotkeyId == IncreaseSpeedHotkeyId) {
        AdjustMovementSpeed(1);
        return true;
    }
    if (hotkeyId == DecreaseSpeedHotkeyId) {
        AdjustMovementSpeed(-1);
        return true;
    }

    return false;
}

bool HandleSizeHotkey(HWND hwnd, WPARAM hotkeyId) {
    if (hotkeyId == IncreaseSizeHotkeyId || hotkeyId == NumpadIncreaseSizeHotkeyId) {
        AdjustWindowSize(hwnd, 40);
        return true;
    }
    if (hotkeyId == DecreaseSizeHotkeyId || hotkeyId == NumpadDecreaseSizeHotkeyId) {
        AdjustWindowSize(hwnd, -40);
        return true;
    }

    return false;
}
