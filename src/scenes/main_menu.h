//
// Created by xinitrix on 01.01.2027.
//

#ifndef THE_BOAT_MAIN_MENU_H
#define THE_BOAT_MAIN_MENU_H

#include "Scene.h"
#include "../extract.h"
#include "../Sprite.h"
#include "../resources.h"
#include "../MidiSound.h"

namespace _MM_hidden {
    inline Sprite* s = nullptr;
    inline MidiSound* midi = nullptr;
    inline MYD3DWINDOW* direct3d_window = nullptr;
    inline MYMAINWINDOW* main_window  = nullptr;
    inline char music_filepath[256] = {0};
    inline int onClose() {
        PostQuitMessage(0);
        return 0;
    }
    inline HWND CreateMainMenu(HWND parent, int x, int y, int w, int h) {
        HWND hwnd = CreateWindowExA(0,
            "static", "", WS_VISIBLE|WS_CHILD|WS_OVERLAPPEDWINDOW|SS_NOTIFY,
            x,y,w,h, parent, nullptr, nullptr, nullptr
        );
        CreateWindowExA(0,
            "button", "PLAY", WS_VISIBLE|WS_CHILD,
            10,10,220,50, hwnd, nullptr, nullptr, nullptr
        );
        CreateWindowExA(0,
            "button", "CREDITS", WS_VISIBLE|WS_CHILD,
            10,60,220,50, hwnd, nullptr, nullptr, nullptr
        );
        CreateWindowExA(0,
            "button", "OpenGameArts", WS_VISIBLE|WS_CHILD,
            10,110,220,50, hwnd, nullptr, nullptr, nullptr
        );
        CreateWindowExA(0,
            "button", "Exit", WS_VISIBLE|WS_CHILD,
            10,160,220,50, hwnd, nullptr, nullptr, nullptr
        );
        set_classic_frame(hwnd);
        return hwnd;
    }

};

struct MainMenu : public Scene {
    int init(MYD3DWINDOW* dx, MYMAINWINDOW* wnd) override {
        char filepath[256] = {0};
        extract_to_temp((const char*)moon_01_png_xz, moon_01_png_xz_len, "12.png", (char**)filepath);
        dylink::printf("%s\n", filepath);

        _MM_hidden::s = new Sprite;
        _MM_hidden::midi = new MidiSound;
        _MM_hidden::direct3d_window = dx;
        _MM_hidden::main_window  = wnd;
        auto& sprite = *_MM_hidden::s;
        auto& midi = *_MM_hidden::midi;


        sprite.init(std::string_view(filepath, dylink::strlen(filepath)), dx->dev);
        sprite.rotate(45.0f);
        sprite.translate(0.6, 0.6, 0.6);

        dylink::memset(_MM_hidden::music_filepath, 0, 256);
        extract_to_temp((const char*)Chrissy_xz, Chrissy_xz_len,
            "Chrissy.mid", (char**)_MM_hidden::music_filepath);
        dylink::printf("%s\n", _MM_hidden::music_filepath);

        midi.load(_MM_hidden::music_filepath);
        //midi.set_loop(true);
        midi.play();

        int posx =  _MM_hidden::main_window->width/4;
        int height = _MM_hidden::main_window->height;
        _MM_hidden::direct3d_window->set_pos_size(posx, 0, posx*4-posx-15, height-60);
        _MM_hidden::direct3d_window->set_on_top();
        _MM_hidden::direct3d_window->onClose = _MM_hidden::onClose;
        _MM_hidden::direct3d_window->set_title("MAIN MENU");
        _MM_hidden::CreateMainMenu(wndclasses::gWorkspaceWindow, 0, 0, posx, height-62);

        return 1;
    }

    int restart() override {
        auto& midi = *_MM_hidden::midi;
        _MM_hidden::direct3d_window->maximize();
        midi.destroy();
        midi.load(_MM_hidden::music_filepath);
        midi.play();
        return 1;
    }

    int process() override {
        _MM_hidden::direct3d_window->dev->Clear(
            0, nullptr, D3DCLEAR_TARGET,
            D3DCOLOR_XRGB(0, 40, 100), 1.0f, 0
        );
        _MM_hidden::direct3d_window->dev->BeginScene();
        _MM_hidden::s->draw();
        _MM_hidden::direct3d_window->dev->EndScene();
        _MM_hidden::direct3d_window->dev->Present(nullptr, nullptr, nullptr, nullptr);
        return 1;
    }

    void destroy() override {
        _MM_hidden::s->destroy();
        _MM_hidden::midi->destroy();
    }
};

#endif //THE_BOAT_MAIN_MENU_H
