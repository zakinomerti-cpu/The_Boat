//
// Created by xinitrix on 01.01.2027.
//

#ifndef THE_BOAT_DX_H
#define THE_BOAT_DX_H

#include <d3d9.h>

inline LPDIRECT3D9       d3d = nullptr;
inline LPDIRECT3DDEVICE9 dev = nullptr;
inline D3DPRESENT_PARAMETERS d3dpp = {0};

inline void D3DINIT(HWND window) {
    d3d = Direct3DCreate9(D3D_SDK_VERSION);
    if (!d3d) ExitProcess(-1);

    d3dpp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    d3dpp.Windowed = TRUE;
    d3dpp.hDeviceWindow = window;

    if (FAILED(d3d->CreateDevice(
        0, D3DDEVTYPE_HAL, window,
        D3DCREATE_SOFTWARE_VERTEXPROCESSING,
        &d3dpp, &dev)))
    {
        MessageBoxA(nullptr, "Failed to create device", "Error", MB_OK);
        exit(-1);
    }
}

#endif //THE_BOAT_DX_H
