//
// Created by xinitrix on 01.01.2027.
//

#ifndef THE_BOAT_DX_H
#define THE_BOAT_DX_H

#include <d3d9.h>

inline LPDIRECT3D9       d3d = nullptr;
struct MYD3DWINDOW {
    LPDIRECT3DDEVICE9 dev = nullptr;
    D3DPRESENT_PARAMETERS p = {0};
    HWND hwnd = nullptr;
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
