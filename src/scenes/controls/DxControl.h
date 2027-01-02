//
// Created by xinitrix on 02.01.2027.
//

#ifndef THE_BOAT_DXCONTROL_H
#define THE_BOAT_DXCONTROL_H

#include "control.h"
#include "d3d9.h"

inline LPDIRECT3D9 d3d;

class DxControl : public Control {
public:
    DxControl() = default;
    ~DxControl() = default;

    static void Direct3D_Init() {
        d3d = Direct3DCreate9(D3D_SDK_VERSION);
        if (!d3d) {
            MessageBoxA(nullptr, "Failed to create d3d!!!", "Error", MB_OK);
            exit(-1);
        }
    }

    void init() {
        p.SwapEffect = D3DSWAPEFFECT_DISCARD;
        p.Windowed = TRUE;
        if (FAILED(d3d->CreateDevice
        (
            0, D3DDEVTYPE_HAL, (HWND)wnd,
            D3DCREATE_SOFTWARE_VERTEXPROCESSING,
            &p, &dev)))
        {
            MessageBoxA(nullptr, "Failed to create device", "Error", MB_OK);
            exit(-1);
        }

        this->ProtectedOnClose = [this](Control* self) {
            dev->Release();
        };

        this->ProtectedOnProcess = [this](Control* self, WndProcParams p) {
            dev->BeginScene();
            if (onProcess) {
                onProcess(self, p);
            }
            dev->EndScene();
            dev->Present(0, 0, 0, 0);
        };
    }

    LPDIRECT3DDEVICE9 get_device() {
        return dev;
    }

    D3DPRESENT_PARAMETERS* get_params() {
        return &p;
    }

private:
    LPDIRECT3DDEVICE9 dev = nullptr;
    D3DPRESENT_PARAMETERS p = {0};
};


#endif //THE_BOAT_DXCONTROL_H
