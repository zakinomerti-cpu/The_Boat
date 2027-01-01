//
// Created by xinitrix on 01.01.2027.
//

#ifndef THE_BOAT_WNDCLASSES_H
#define THE_BOAT_WNDCLASSES_H

#include <windows.h>
#include "background.h"
#include "dx.h"



//-----------------------------------------------------------------------------
// structures
//-----------------------------------------------------------------------------
struct MYD3DWINDOW {
    Background bkg;
    HWND hwnd = nullptr;
    void update() {
        bkg.draw();
    }
};



//-----------------------------------------------------------------------------
// globals
//-----------------------------------------------------------------------------
inline HWND gMainWindow = nullptr;
inline HWND gWorkspaceWindow = nullptr;
inline HWND gMyEditWindow = nullptr;
inline MYD3DWINDOW* DxWindow = nullptr;



//-----------------------------------------------------------------------------
// MainWindow
//-----------------------------------------------------------------------------
static LRESULT CALLBACK MainWindowProc
(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
        case WM_CREATE: {
            CreateWindowA("button", "btn", WS_CHILD|WS_VISIBLE, 1, 1, 50, 50,
                hwnd, nullptr, nullptr, nullptr);
            return 0;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        case WM_KEYDOWN:
            if (wp == VK_ESCAPE) {
                PostQuitMessage(0);
            }
            return 0;
        case WM_PAINT: {
            auto black = CreateSolidBrush(RGB(0, 0, 0));
            PAINTSTRUCT ps;
            auto hdc = BeginPaint(hwnd, &ps);

            FillRect(hdc, &ps.rcPaint, black);

            EndPaint(hwnd, &ps);
            DeleteObject(black);
            return 0;
        }
    }

    return DefWindowProcA(hwnd, msg, wp, lp);
}

inline HWND CreateMainWindow(const char* title, int width, int height) {
    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = MainWindowProc;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = "MainWindow";
    wc.hInstance = GetModuleHandle(nullptr);
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    if (!RegisterClassExA(&wc)) return nullptr;

    gMainWindow = CreateWindowExA(0, wc.lpszClassName, title,
        WS_OVERLAPPEDWINDOW|WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT,
        width, height,
        nullptr, nullptr, wc.hInstance, nullptr);
    return gMainWindow;
}



//-----------------------------------------------------------------------------
// WorkSpace
//-----------------------------------------------------------------------------
static LRESULT CALLBACK WorkspaceProc
(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    return DefWindowProcA(hwnd, msg, wp, lp);
}

inline HWND CreateWorkspaceWindow() {

    if (!gMainWindow) {
        MessageBoxA(nullptr, "MainWindow not init!", "Error", MB_OK);
        exit(-1);
    }
    RECT r;
    GetClientRect(gMainWindow, &r);
    int width = r.right - r.left - 100;
    int height = r.bottom - r.top - 100;

    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WorkspaceProc;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = "WorkspaceWindow";
    wc.hInstance = GetModuleHandle(nullptr);
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    if (!RegisterClassExA(&wc)) return nullptr;

    gWorkspaceWindow = CreateWindowExA(0, wc.lpszClassName, wc.lpszClassName,
        WS_OVERLAPPEDWINDOW|WS_VISIBLE|WS_CLIPCHILDREN|WS_CHILD,
        50, 50,
        width, height,
        gMainWindow, nullptr, wc.hInstance, nullptr);
    return gWorkspaceWindow;
}



//-----------------------------------------------------------------------------
// DxWindow
//-----------------------------------------------------------------------------
static LRESULT CALLBACK DxProc
(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    if (msg == WM_CREATE) {
    }

    if (msg == WM_DESTROY) {
        DxWindow->bkg.destroy();
        return 0;
    }
    if (msg == WM_SIZE) {
        if (!dev) return 0;
        D3DVIEWPORT9 vp = {0};
        vp.X = 0;
        vp.Y = 0;
        vp.Width = LOWORD(lp);
        vp.Height = HIWORD(lp);
        vp.MinZ = 0.0f;
        vp.MaxZ = 1.0f;

        d3dpp.BackBufferWidth = vp.Width;
        d3dpp.BackBufferHeight = vp.Height;
        dev->Reset(&d3dpp);
        dev->SetViewport(&vp);
        DxWindow->bkg.recreate(vp.Width, vp.Height);
        return 0;
    }
    if (msg == WM_CREATE) {
        return 0;
    }

    if (msg == 0x9998) {
    }

    return DefWindowProcA(hwnd, msg, wp, lp);
}

inline MYD3DWINDOW* CreateDxWindow() {

    if (!gWorkspaceWindow) {
        MessageBoxA(nullptr, "Workspace not init!", "Error", MB_OK);
        exit(-1);
    }

    DxWindow = new MYD3DWINDOW();
    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = DxProc;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = "DxWindow";
    wc.hInstance = GetModuleHandle(nullptr);
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    if (!RegisterClassExA(&wc)) return nullptr;

    DxWindow->hwnd = CreateWindowExA(0, wc.lpszClassName, wc.lpszClassName,
        WS_OVERLAPPEDWINDOW|WS_VISIBLE|WS_CHILD,
        50, 50,
        300, 300,
        gWorkspaceWindow, nullptr, wc.hInstance, nullptr);

    D3DINIT(DxWindow->hwnd);
    return DxWindow;
}



//-----------------------------------------------------------------------------
// EditWindow
//-----------------------------------------------------------------------------
static LRESULT CALLBACK MyEditProc
(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    return DefWindowProcA(hwnd, msg, wp, lp);
}

inline HWND CreateMyEditWindow() {
    if (!gWorkspaceWindow) {
        MessageBoxA(nullptr, "Workspace not init!", "Error", MB_OK);
        exit(-1);
    }

    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = MyEditProc;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = "MyEditWindow";
    wc.hInstance = GetModuleHandle(nullptr);
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    if (!RegisterClassExA(&wc)) return nullptr;

    gMyEditWindow = CreateWindowExA(0, wc.lpszClassName, wc.lpszClassName,
        WS_OVERLAPPEDWINDOW|WS_VISIBLE|WS_CHILD,
        50, 50,
        300, 300,
        gWorkspaceWindow, nullptr, wc.hInstance, nullptr);
    return gMyEditWindow;
}



#endif //THE_BOAT_WNDCLASSES_H
