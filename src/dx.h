//
// Created by xinitrix on 01.01.2027.
//

#ifndef THE_BOAT_DX_H
#define THE_BOAT_DX_H

#include <d3d9.h>
#include <functional>

inline LPDIRECT3D9       d3d = nullptr;
struct MYD3DWINDOW {
    LPDIRECT3DDEVICE9 dev = nullptr;
    D3DPRESENT_PARAMETERS p = {0};
    HWND hwnd = nullptr;
    void maximize() const {
        ShowWindow(hwnd, SW_MAXIMIZE);
    }
    void minimize() const {
        ShowWindow(hwnd, SW_MINIMIZE);
    }
    void set_pos(int x, int y) const {
        SetWindowPos(
            hwnd, nullptr, x, y, 0, 0,
            SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE
        );
    }
    void set_size(int w, int h) const {
        SetWindowPos(
            hwnd, nullptr, 0, 0, w, h,
            SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE
        );
    }
    void set_pos_size(int x, int y, int w, int h) const {
        SetWindowPos(
            hwnd, NULL, x, y, w, h,
            SWP_NOZORDER | SWP_NOACTIVATE
        );
    }
    void set_active() const {
        SetWindowPos(
            hwnd, NULL, 0,0,0,0,
            SWP_NOMOVE|SWP_NOSIZE
        );
    }
    void set_on_top() const {
        SetWindowPos(
            hwnd, NULL, 0,0,0,0,
            SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE
        );
    }
    void hide() const {
        ShowWindow(hwnd, SW_HIDE);
    }
    void show() const {
        ShowWindow(hwnd, SW_SHOW);
    }
    void set_title(const char* title) const {
        SetWindowTextA(hwnd, title);
    }
    void set_child(HWND hwnd) {

    }

    std::function<int()> onClose = nullptr;
    std::function<int()> onProcess = nullptr;
    std::function<int()> onDestroy = nullptr;

};

inline void D3DINIT(MYD3DWINDOW* wnd) {
    d3d = Direct3DCreate9(D3D_SDK_VERSION);
    if (!d3d) ExitProcess(-1);

    wnd->p.SwapEffect = D3DSWAPEFFECT_DISCARD;
    wnd->p.Windowed = TRUE;
    wnd->p.hDeviceWindow = wnd->hwnd;

    if (FAILED(d3d->CreateDevice(
        0, D3DDEVTYPE_HAL, wnd->hwnd,
        D3DCREATE_SOFTWARE_VERTEXPROCESSING,
        &wnd->p, &wnd->dev)))
    {
        MessageBoxA(nullptr, "Failed to create device", "Error", MB_OK);
        exit(-1);
    }
}

#endif //THE_BOAT_DX_H
