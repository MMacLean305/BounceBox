#pragma once

#include <windows.h>

constexpr WPARAM CloseKeybind = VK_ESCAPE;
constexpr UINT ModifiedCloseKeybind = 'Q';
constexpr UINT SpawnPopupKeybind = 'A';
constexpr UINT SpawnPopupModifierKeybind = MOD_CONTROL | MOD_SHIFT;
constexpr UINT KillAllPopupModifierKeybind = MOD_CONTROL | MOD_ALT | MOD_SHIFT;
constexpr UINT IncreaseSpeedKeybind = VK_UP;
constexpr UINT DecreaseSpeedKeybind = VK_DOWN;
constexpr UINT SpeedModifierKeybind = MOD_CONTROL | MOD_ALT;
constexpr int SpeedControlModifierKey = VK_CONTROL;
constexpr int SpeedAltModifierKey = VK_MENU;
constexpr int IncreaseSpeedHotkeyId = 1;
constexpr int DecreaseSpeedHotkeyId = 2;
constexpr UINT IncreaseSizeKeybind = VK_OEM_PLUS;
constexpr UINT DecreaseSizeKeybind = VK_OEM_MINUS;
constexpr UINT NumpadIncreaseSizeKeybind = VK_ADD;
constexpr UINT NumpadDecreaseSizeKeybind = VK_SUBTRACT;
constexpr UINT MainPlusModifierKeybind = MOD_CONTROL | MOD_ALT | MOD_SHIFT;
constexpr int IncreaseSizeHotkeyId = 3;
constexpr int DecreaseSizeHotkeyId = 4;
constexpr int NumpadIncreaseSizeHotkeyId = 5;
constexpr int NumpadDecreaseSizeHotkeyId = 6;
constexpr int ModifiedCloseHotkeyId = 7;
constexpr int SpawnPopupHotkeyId = 8;
constexpr int KillAllPopupHotkeyId = 9;

bool RegisterCloseKeybind(HWND hwnd);
void UnregisterCloseKeybind(HWND hwnd);
bool RegisterSpawnKeybind(HWND hwnd);
void UnregisterSpawnKeybind(HWND hwnd);
bool RegisterKillAllPopupKeybind(HWND hwnd);
void UnregisterKillAllPopupKeybind(HWND hwnd);
bool RegisterSpeedKeybinds(HWND hwnd);
void UnregisterSpeedKeybinds(HWND hwnd);
bool RegisterSizeKeybinds(HWND hwnd);
void UnregisterSizeKeybinds(HWND hwnd);
bool HandleKeybind(HWND hwnd, WPARAM key);
bool HandleCloseHotkey(HWND hwnd, WPARAM hotkeyId, LPARAM keyData);
bool HandleSpawnHotkey(HWND hwnd, WPARAM hotkeyId);
bool HandleKillAllPopupHotkey(WPARAM hotkeyId);
bool HandleSpeedHotkey(WPARAM hotkeyId);
bool HandleSizeHotkey(HWND hwnd, WPARAM hotkeyId);