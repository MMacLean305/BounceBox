#include "window.h"
#include "movement.h"
#include "keybind.h"
#include <gdiplus.h>
#include <objbase.h>
#include <cstddef>
#include <cstring>
#include <memory>
#include <unordered_map>
#include <utility>
#include <vector>

#ifndef BOUNCEBOX_EMBEDDED_IMAGE_COUNT
#define BOUNCEBOX_EMBEDDED_IMAGE_COUNT 0
#endif

struct EmbeddedImage {
    std::shared_ptr<IStream> stream;
    std::unique_ptr<Gdiplus::Image> image;
};

static int popupWindowCount = 0;
static ULONG_PTR gdiplusToken = 0;
static std::vector<EmbeddedImage> images;
static std::unordered_map<HWND, std::size_t> windowImages;
static std::size_t nextImageIndex = 0;

static bool LoadEmbeddedImage(WORD resourceId) {
    HMODULE module = GetModuleHandleW(nullptr);
    HRSRC resource = FindResourceW(
        module,
        MAKEINTRESOURCEW(resourceId),
        MAKEINTRESOURCEW(10)
    );
    if (resource == nullptr) {
        return false;
    }

    const DWORD imageSize = SizeofResource(module, resource);
    HGLOBAL loadedResource = LoadResource(module, resource);
    const void* resourceData = loadedResource == nullptr ? nullptr : LockResource(loadedResource);
    if (imageSize == 0 || resourceData == nullptr) {
        return false;
    }

    HGLOBAL imageMemory = GlobalAlloc(GMEM_MOVEABLE, imageSize);
    if (imageMemory == nullptr) {
        return false;
    }

    void* imageBuffer = GlobalLock(imageMemory);
    if (imageBuffer == nullptr) {
        GlobalFree(imageMemory);
        return false;
    }
    std::memcpy(imageBuffer, resourceData, imageSize);
    GlobalUnlock(imageMemory);

    IStream* rawStream = nullptr;
    if (FAILED(CreateStreamOnHGlobal(imageMemory, TRUE, &rawStream))) {
        GlobalFree(imageMemory);
        return false;
    }

    std::shared_ptr<IStream> stream(rawStream, [](IStream* value) {
        value->Release();
    });
    std::unique_ptr<Gdiplus::Image> image(Gdiplus::Image::FromStream(stream.get()));
    if (!image || image->GetLastStatus() != Gdiplus::Ok) {
        return false;
    }

    images.push_back({ std::move(stream), std::move(image) });
    return true;
}

bool InitializeImageSupport() {
    Gdiplus::GdiplusStartupInput startupInput;
    if (Gdiplus::GdiplusStartup(&gdiplusToken, &startupInput, nullptr) != Gdiplus::Ok) {
        gdiplusToken = 0;
        return false;
    }

    for (int i = 0; i < BOUNCEBOX_EMBEDDED_IMAGE_COUNT; ++i) {
        if (!LoadEmbeddedImage(static_cast<WORD>(101 + i))) {
            ShutdownImageSupport();
            return false;
        }
    }

    return true;
}

void ShutdownImageSupport() {
    windowImages.clear();
    images.clear();
    if (gdiplusToken != 0) {
        Gdiplus::GdiplusShutdown(gdiplusToken);
        gdiplusToken = 0;
    }
}

bool HasLoadedImages() {
    return !images.empty();
}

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
        case WM_PAINT: {
            PAINTSTRUCT paint = {};
            HDC hdc = BeginPaint(hwnd, &paint);
            RECT client = {};
            GetClientRect(hwnd, &client);
            FillRect(hdc, &client, GetSysColorBrush(COLOR_WINDOW));

            const auto imageEntry = windowImages.find(hwnd);
            if (imageEntry != windowImages.end() && imageEntry->second < images.size()) {
                Gdiplus::Image* image = images[imageEntry->second].image.get();
                const UINT imageWidth = image->GetWidth();
                const UINT imageHeight = image->GetHeight();
                const int clientWidth = client.right - client.left;
                const int clientHeight = client.bottom - client.top;

                if (imageWidth > 0 && imageHeight > 0 && clientWidth > 0 && clientHeight > 0) {
                    const double widthScale = static_cast<double>(clientWidth) / imageWidth;
                    const double heightScale = static_cast<double>(clientHeight) / imageHeight;
                    const double scale = widthScale < heightScale ? widthScale : heightScale;
                    const int drawWidth = static_cast<int>(imageWidth * scale);
                    const int drawHeight = static_cast<int>(imageHeight * scale);
                    Gdiplus::Graphics graphics(hdc);
                    graphics.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
                    graphics.DrawImage(
                        image,
                        (clientWidth - drawWidth) / 2,
                        (clientHeight - drawHeight) / 2,
                        drawWidth,
                        drawHeight
                    );
                }
            }
            else {
                const wchar_t* message = L"Add images to the project images folder and rebuild";
                SetBkMode(hdc, TRANSPARENT);
                DrawTextW(hdc, message, -1, &client, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            }

            EndPaint(hwnd, &paint);
            return 0;
        }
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
            windowImages.erase(hwnd);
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
        if (!images.empty()) {
            windowImages[hwnd] = nextImageIndex++ % images.size();
        }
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

