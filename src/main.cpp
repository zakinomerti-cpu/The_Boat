#include <windows.h>
#include <d3d9.h>
#include "Sprite.h"
#include <string_view>
#include <gdiplus.h>
#include "dylink.h"
#include "resources.h"
#include "Background.h"
#include "extract.h"
#include "MidiSound.h"
#include "dx.h"
#include "wndclasses.h"

Background* bkg_global;


extern "C" int entry() {

    ULONG_PTR gdiplusToken = 0;
    Gdiplus::GdiplusStartupInput gdiplusStartupInput;
    Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, nullptr);

    CreateMainWindow("main", 1024, 768);
    CreateWorkspaceWindow();
    CreateMyEditWindow();
    MYD3DWINDOW* dxWindow = CreateDxWindow();


    char filepath[256] = {0};
    extract_to_temp((const char*)moon_01_png_xz, moon_01_png_xz_len, "12.png", (char**)&filepath);
    dylink::printf("%s\n", filepath);
    Sprite sprite;
    sprite.init(std::string_view(filepath, dylink::strlen(filepath)), dev);

    sprite.rotate(45.0f);
    sprite.translate(0.6, 0.6, 0.6);
    dxWindow->bkg.init(512, 512, dev);

    dylink::memset(filepath, 0, 256);
    extract_to_temp((const char*)Chrissy_xz, Chrissy_xz_len, "Chrissy.mid", (char**)&filepath);
    dylink::printf("%s\n", filepath);

    MidiSound midi;
    midi.load(filepath);
    //midi.set_loop(true);
    midi.play();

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

        dxWindow->update();
        sprite.draw();

        dev->EndScene();
        dev->Present(nullptr, nullptr, nullptr, nullptr);
    }

    sprite.destroy();
    dev->Release();
    d3d->Release();
    Gdiplus::GdiplusShutdown(gdiplusToken);
    ExitProcess(0);
}
