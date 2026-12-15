#pragma once
#include <windows.h>

bool StartMovement(HWND hwnd);
void UpdateMovement(HWND hwnd);
void StopMovement(HWND hwnd);
void AdjustMovementSpeed(int adjustment);