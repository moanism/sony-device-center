#include "GlobalHotkey.h"

#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

namespace sony::devicecenter {

#ifdef Q_OS_WIN
namespace {
constexpr int kHotkeyId = 0x5344; // arbitrary, unique within this window
constexpr wchar_t kWindowClass[] = L"SonyDeviceCenterHotkeyWindow";

LRESULT CALLBACK hotkeyWindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_HOTKEY && wParam == static_cast<WPARAM>(kHotkeyId)) {
        if (auto* owner = reinterpret_cast<GlobalHotkey*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA)))
            owner->notifyActivated();
        return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}
} // namespace

GlobalHotkey::GlobalHotkey(QObject* parent) : QObject(parent) {
    HINSTANCE instance = GetModuleHandleW(nullptr);
    WNDCLASSW wc{};
    wc.lpfnWndProc = hotkeyWindowProc;
    wc.hInstance = instance;
    wc.lpszClassName = kWindowClass;
    RegisterClassW(&wc); // fails harmlessly if already registered

    // A message-only window receives WM_HOTKEY through Qt's normal message
    // pump on this (GUI) thread, without being visible or in the taskbar.
    HWND hwnd = CreateWindowExW(0, kWindowClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, instance, nullptr);
    if (!hwnd) return;
    SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));
    _window = hwnd;
    _registered = RegisterHotKey(hwnd, kHotkeyId, MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, 'Q') != 0;
}

GlobalHotkey::~GlobalHotkey() {
    if (auto hwnd = static_cast<HWND>(_window)) {
        if (_registered) UnregisterHotKey(hwnd, kHotkeyId);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        DestroyWindow(hwnd);
    }
}
#else
GlobalHotkey::GlobalHotkey(QObject* parent) : QObject(parent) {}
GlobalHotkey::~GlobalHotkey() = default;
#endif

} // namespace sony::devicecenter
