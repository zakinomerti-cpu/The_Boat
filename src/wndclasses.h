//
// Created by xinitrix on 01.01.2027.
//

#ifndef THE_BOAT_WNDCLASSES_H
#define THE_BOAT_WNDCLASSES_H

#include <windows.h>
#include "background.h"
#include "dx.h"
#include <uxtheme.h>

/*
function created with google ai search
*/
inline void set_classic_frame(HWND hwnd) {
    // Отключаем тему Windows 10/11 для этого окна
    SetWindowTheme(hwnd, L"", L"");

    // Добавляем классическую объёмную внутреннюю рамку (при желании)
    LONG_PTR ex = GetWindowLongPtrA(hwnd, GWL_EXSTYLE);
    SetWindowLongPtrA(hwnd, GWL_EXSTYLE, ex | WS_EX_CLIENTEDGE);
}


//-----------------------------------------------------------------------------
// structures
//-----------------------------------------------------------------------------
struct MYMAINWINDOW {
    HWND hwnd = nullptr;
    int width = 0;
    int height = 0;
    HWND main_menu          = nullptr;
    HWND program_turn       = nullptr;
    HWND program_step       = nullptr;
    HWND program_reset      = nullptr;
    HWND program_exec_sped  = nullptr;
    HWND turn_music         = nullptr;
    HWND turn_sfx           = nullptr;
    HWND about              = nullptr;
    HWND show_help          = nullptr;

    void set_title(const char* title) const {
        SetWindowTextA(hwnd, title);
    }
};

struct MYEDITWINDOW {

};



//-----------------------------------------------------------------------------
// globals
//-----------------------------------------------------------------------------
namespace wndclasses {
    inline HWND gWorkspaceWindow        = nullptr;
    inline HWND gMyEditWindow           = nullptr;
    inline HWND gToolBox                = nullptr;
    inline MYMAINWINDOW* MainWindow     = nullptr;
    inline MYD3DWINDOW*  DxWindow       = nullptr;
};


//-----------------------------------------------------------------------------
// wndclasses::MainWindow
//-----------------------------------------------------------------------------
inline HICON isRunningIcon = nullptr;
inline HICON isNotRunningIcon = nullptr;
static LRESULT CALLBACK MainWindowProc
(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
        case WM_SIZE: {
            wndclasses::MainWindow->width  = LOWORD(lp);
            wndclasses::MainWindow->height = HIWORD(lp);
            SendMessage(wndclasses::gWorkspaceWindow, 0x9997, 0, lp);
            return 0;
        }
        case WM_CREATE: {
            wndclasses::MainWindow->main_menu = CreateWindowA("button", "MAIN MENU",
                WS_CHILD|WS_VISIBLE, 5, 0, 145, 50,
                hwnd, nullptr, nullptr, nullptr
            );
            wndclasses::MainWindow->program_turn      = CreateWindowA("button", "RUN",
                WS_CHILD|WS_VISIBLE, 200, 0, 50, 50,
                hwnd, nullptr, nullptr, nullptr
            );
            wndclasses::MainWindow->program_step       = CreateWindowA("button", "STEP",
                WS_CHILD|WS_VISIBLE, 250, 0, 50, 50,
                hwnd, nullptr, nullptr, nullptr
            );
            wndclasses::MainWindow->program_reset      = CreateWindowA("button", "RESET",
                WS_CHILD|WS_VISIBLE, 300, 0, 75, 50,
                hwnd, nullptr, nullptr, nullptr
            );
            wndclasses::MainWindow->program_exec_sped  = CreateWindowA("button", "SPEED 1",
                WS_CHILD|WS_VISIBLE, 375, 0, 75, 50,
                hwnd, nullptr, nullptr, nullptr
            );

            wndclasses::MainWindow->turn_music     = CreateWindowA("button", "SETTINGS",
                WS_CHILD|WS_VISIBLE, 500, 0, 100, 50,
                hwnd, nullptr, nullptr, nullptr
            );
            wndclasses::MainWindow->turn_sfx       = CreateWindowA("button", "RESET UI",
                WS_CHILD|WS_VISIBLE, 600, 0, 100, 50,
                hwnd, nullptr, nullptr, nullptr
            );
            wndclasses::MainWindow->about          = CreateWindowA("button", "ABOUT",
                WS_CHILD|WS_VISIBLE, 700, 0, 75, 50,
                hwnd, nullptr, nullptr, nullptr
            );
            wndclasses::MainWindow->show_help      = CreateWindowA("button", "HELP",
                WS_CHILD|WS_VISIBLE, 775, 0, 50, 50,
                hwnd, nullptr, nullptr, nullptr
            );

            HWND show_trails        = nullptr;
            HWND show_grav_levels   = nullptr;
            HWND show_code_edit = nullptr;
            HWND show_dx_window = nullptr;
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
        case WM_GETMINMAXINFO:
            ((MINMAXINFO*)lp)->ptMinTrackSize = { 1024, 768 };
            return 0;
    }

    return DefWindowProcA(hwnd, msg, wp, lp);
}

inline HWND CreateMainWindow(const char* title, int width, int height) {
    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = MainWindowProc;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = "wndclasses::MainWindow";
    wc.hInstance = GetModuleHandle(nullptr);
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    if (!RegisterClassExA(&wc)) return nullptr;

    wndclasses::MainWindow = new MYMAINWINDOW();
    wndclasses::MainWindow->hwnd = CreateWindowExA(0, wc.lpszClassName, title,
        WS_OVERLAPPEDWINDOW|WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT,
        width, height,
        nullptr, nullptr, wc.hInstance, nullptr);
    set_classic_frame(wndclasses::MainWindow->hwnd);
    return wndclasses::MainWindow->hwnd;
}



//-----------------------------------------------------------------------------
// WorkSpace
//-----------------------------------------------------------------------------
#define XOFFSET 5
#define YOFFSET 50
static LRESULT CALLBACK WorkspaceProc
(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
        case 0x9997: {
            RECT r;
            GetClientRect(hwnd, &r);
            int width = LOWORD(lp);
            int height = HIWORD(lp);
            MoveWindow
            (
                wndclasses::gWorkspaceWindow,
                r.left+XOFFSET,
                r.top+YOFFSET,
                width-XOFFSET*2,
                height-YOFFSET-5,
                TRUE
            );
            SendMessageA(wndclasses::gToolBox, 0x9997, width, height);
            return 0;
        }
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

inline HWND CreateWorkspaceWindow() {

    if (!wndclasses::MainWindow->hwnd) {
        MessageBoxA(nullptr, "wndclasses::MainWindow not init!", "Error", MB_OK);
        exit(-1);
    }
    RECT r;
    GetClientRect(wndclasses::MainWindow->hwnd, &r);
    int width = r.right - r.left - XOFFSET*2;
    int height = r.bottom - r.top - YOFFSET-5;

    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = WorkspaceProc;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = "WorkspaceWindow";
    wc.hInstance = GetModuleHandle(nullptr);
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    if (!RegisterClassExA(&wc)) return nullptr;

    wndclasses::gWorkspaceWindow = CreateWindowExA(0, wc.lpszClassName, wc.lpszClassName,
        WS_VISIBLE|WS_CLIPCHILDREN|WS_CHILD,
        5, 50,
        width, height,
        wndclasses::MainWindow->hwnd, nullptr, wc.hInstance, nullptr);
    set_classic_frame(wndclasses::gWorkspaceWindow);
    return wndclasses::gWorkspaceWindow;
}



//-----------------------------------------------------------------------------
// wndclasses::DxWindow
//-----------------------------------------------------------------------------
static LRESULT CALLBACK DxProc
(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{

    if (msg == WM_CLOSE) {
        if (wndclasses::DxWindow->onClose) {
            return wndclasses::DxWindow->onClose();
        }
        ShowWindow(hwnd, SW_HIDE);
    }

    if (msg == WM_CREATE) {
    }

    if (msg == WM_DESTROY) {
        return 0;
    }
    if (msg == WM_SIZE) {
        auto* dev = wndclasses::DxWindow->dev;
        if (!dev) return 0;

        UINT width  = LOWORD(lp);
        UINT height = HIWORD(lp);

        if (width == 0 || height == 0)
            return 0;

        wndclasses::DxWindow->p.BackBufferWidth  = width;
        wndclasses::DxWindow->p.BackBufferHeight = height;

        dev->Reset(&wndclasses::DxWindow->p);
        D3DVIEWPORT9 vp = {};
        vp.X      = 0;
        vp.Y      = 0;
        vp.Width  = width;
        vp.Height = height;
        vp.MinZ   = 0.0f;
        vp.MaxZ   = 1.0f;

        dev->SetViewport(&vp);
        D3DMATRIX projection = MatrixIdentity();
        projection._11 = static_cast<float>(height) /
                         static_cast<float>(width);

        dev->SetTransform(D3DTS_PROJECTION, &projection);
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

    if (!wndclasses::gWorkspaceWindow) {
        MessageBoxA(nullptr, "Workspace not init!", "Error", MB_OK);
        exit(-1);
    }

    wndclasses::DxWindow = new MYD3DWINDOW();
    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = DxProc;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = "wndclasses::DxWindow";
    wc.hInstance = GetModuleHandle(nullptr);
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    if (!RegisterClassExA(&wc)) return nullptr;

    wndclasses::DxWindow = new MYD3DWINDOW();
    wndclasses::DxWindow->hwnd = CreateWindowExA(0, wc.lpszClassName, wc.lpszClassName,
        WS_OVERLAPPEDWINDOW|WS_VISIBLE|WS_CHILD|WS_CLIPSIBLINGS,
        50, 50,
        300, 300,
        wndclasses::gWorkspaceWindow, nullptr, wc.hInstance, nullptr);

    D3DINIT(wndclasses::DxWindow);
    set_classic_frame(wndclasses::DxWindow->hwnd);
    return wndclasses::DxWindow;
}



//-----------------------------------------------------------------------------
// EditWindow
//-----------------------------------------------------------------------------
static LRESULT CALLBACK MyEditProc
(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
        case WM_CREATE: {
            CreateWindowExA(0, "edit", "CODE; \n", WS_CHILD|WS_VISIBLE,
                0, 0, 300, 300,
                hwnd, nullptr, nullptr, nullptr
            );
        }
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

inline HWND CreateMyEditWindow() {
    if (!wndclasses::gWorkspaceWindow) {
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

    wndclasses::gMyEditWindow = CreateWindowExA(0, wc.lpszClassName, wc.lpszClassName,
        WS_OVERLAPPEDWINDOW|WS_VISIBLE|WS_CHILD|WS_CLIPSIBLINGS,
        50, 50,
        300, 300,
        wndclasses::gWorkspaceWindow, nullptr, wc.hInstance, nullptr);

    set_classic_frame(wndclasses::gMyEditWindow);
    return wndclasses::gMyEditWindow;
}



//-----------------------------------------------------------------------------
// ToolBoxWindow
//-----------------------------------------------------------------------------
static LRESULT CALLBACK ToolBoxProc
(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
        case 0x9997: {
            RECT r;
            int width = wp;
            int height = lp / 4;
            GetClientRect(wndclasses::gWorkspaceWindow, &r);
            MoveWindow
            (
                wndclasses::gToolBox,
                r.left+10,
                r.top+height*3-50,
                r.right-r.left-20,
                (r.bottom-r.top)/4,
                TRUE
            );
            return 0;
        }
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}
inline HWND CreateToolBoxWindow() {
    if (!wndclasses::gWorkspaceWindow) {
        MessageBoxA(nullptr, "Workspace not init!", "Error", MB_OK);
        exit(-1);
    }

    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = ToolBoxProc;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = "ToolBoxWindow";
    wc.hInstance = GetModuleHandle(nullptr);
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    if (!RegisterClassExA(&wc)) return nullptr;

    RECT r;
    GetClientRect(wndclasses::gWorkspaceWindow, &r);


    DWORD style = WS_CHILD | WS_VISIBLE | WS_BORDER | WS_CLIPSIBLINGS;
    wndclasses::gToolBox = CreateWindowExA(0, wc.lpszClassName, "TOOLBOX",
        style,
        r.left+10, r.top+(r.bottom-r.top)/4*3-5,
        r.right-r.left-20, (r.bottom-r.top)/4,
        wndclasses::gWorkspaceWindow, nullptr, wc.hInstance, nullptr);

    set_classic_frame(wndclasses::gToolBox);
    return wndclasses::gToolBox;
}

inline void window_system_init(MYMAINWINDOW** main, MYD3DWINDOW** d3d) {
    CreateMainWindow("main", 1024, 768);
    CreateWorkspaceWindow();
    CreateMyEditWindow();
    CreateDxWindow();
    CreateToolBoxWindow();
    (*main) = wndclasses::MainWindow;
    (*d3d) = wndclasses::DxWindow;
}

#endif //THE_BOAT_WNDCLASSES_H
