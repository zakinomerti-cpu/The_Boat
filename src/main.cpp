#include <windows.h>
#include <d3d9.h>
#include "Sprite.h"
#include <string_view>
#include <gdiplus.h>
#include "dylink.h"
#include "resources.h"
#include "Background.h"

static LPDIRECT3D9       d3d = nullptr;
static LPDIRECT3DDEVICE9 dev = nullptr;
D3DPRESENT_PARAMETERS d3dpp = {0};

struct Vertex {
    float x, y, z;
    float u, v;
};

#define FVF_2D (D3DFVF_XYZ | D3DFVF_TEX1)

Background* bkg_global;
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    if (msg == WM_SIZE) {
        if (!dev) return 0;
        D3DVIEWPORT9 vp = {};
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
        bkg_global->recreate(vp.Width, vp.Height);
        return 0;
    }
    if (msg == WM_CREATE) {
        //bkg_global->recreate(500, 500);
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}


extern "C" int entry() {
    WNDCLASSA wc = {0};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandleA(nullptr);
    wc.lpszClassName = "class";
    RegisterClassA(&wc);

    ULONG_PTR gdiplusToken = 0;
    Gdiplus::GdiplusStartupInput gdiplusStartupInput;
    Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, nullptr);

    HWND hwnd = CreateWindowExA(
        0, "class", "class",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT, 500, 500,
        nullptr, nullptr, wc.hInstance, nullptr
    );

    d3d = Direct3DCreate9(D3D_SDK_VERSION);
    if (!d3d) ExitProcess(-1);

    d3dpp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    d3dpp.Windowed = TRUE;
    d3dpp.hDeviceWindow = hwnd;

    if (FAILED(d3d->CreateDevice(
        0, D3DDEVTYPE_HAL, hwnd,
        D3DCREATE_SOFTWARE_VERTEXPROCESSING,
        &d3dpp, &dev)))
    {
        ExitProcess(-1);
    }

    bkg_global = new Background();
    Background& bkg = *bkg_global;

    Sprite sprite;
    sprite.init(planet_03, 256, 256, dev);
    sprite.rotate(45.0f);
    sprite.translate(0.6, 0.6, 0.6);

    bkg.init(512, 512, dev);


    MSG msg = {};
    while (msg.message != WM_QUIT) {
        if (PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
            continue;
        }

        dev->Clear(
            0, nullptr, D3DCLEAR_TARGET,
            D3DCOLOR_XRGB(0, 40, 100), 1.0f, 0
        );
        dev->BeginScene();

        bkg.draw();
        sprite.draw();

        dev->EndScene();
        dev->Present(nullptr, nullptr, nullptr, nullptr);
    }

    bkg.destroy();
    sprite.destroy();
    dev->Release();
    d3d->Release();
    Gdiplus::GdiplusShutdown(gdiplusToken);
    ExitProcess(0);
}
