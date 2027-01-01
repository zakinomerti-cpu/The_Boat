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
#include "scenes/main_menu.h"

Background* bkg_global;


extern "C" int entry() {

    ULONG_PTR gdiplusToken = 0;
    Gdiplus::GdiplusStartupInput gdiplusStartupInput;
    Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, nullptr);

    MYMAINWINDOW* main_window;
    MYD3DWINDOW* d3d_window;
    window_system_init(&main_window, &d3d_window);

    auto* mainMenu = new MainMenu();
    mainMenu->init(d3d_window, main_window);

    MSG msg = {};
    while (msg.message != WM_QUIT) {
        if (PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
        mainMenu->process();
    }

    d3d_window->dev->Release();
    d3d->Release();
    Gdiplus::GdiplusShutdown(gdiplusToken);
    ExitProcess(0);
}
