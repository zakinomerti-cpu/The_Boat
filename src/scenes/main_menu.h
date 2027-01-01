//
// Created by xinitrix on 01.01.2027.
//

#ifndef THE_BOAT_MAIN_MENU_H
#define THE_BOAT_MAIN_MENU_H

#include "Scene.h"
#include "../extract.h"
#include "../Sprite.h"
#include "../resources.h"

namespace _MM_hidden {
    inline Sprite* s = nullptr;
    inline MidiSound* midi = nullptr;
    inline MYD3DWINDOW* dx = nullptr;
    inline MYMAINWINDOW* w  = nullptr;
};

struct MainMenu : public Scene {
    int init(MYD3DWINDOW* dx, MYMAINWINDOW* wnd) override {
        char filepath[256] = {0};
        extract_to_temp((const char*)moon_01_png_xz, moon_01_png_xz_len, "12.png", (char**)&filepath);
        dylink::printf("%s\n", filepath);

        _MM_hidden::s = new Sprite;
        _MM_hidden::midi = new MidiSound;
        _MM_hidden::dx = dx;
        _MM_hidden::w  = wnd;
        auto& sprite = *_MM_hidden::s;
        auto& midi = *_MM_hidden::midi;


        sprite.init(std::string_view(filepath, dylink::strlen(filepath)), dx->dev);

        sprite.rotate(45.0f);
        sprite.translate(0.6, 0.6, 0.6);

        dylink::memset(filepath, 0, 256);
        extract_to_temp((const char*)Chrissy_xz, Chrissy_xz_len, "Chrissy.mid", (char**)&filepath);
        dylink::printf("%s\n", filepath);

        midi.load(filepath);
        //midi.set_loop(true);
        midi.play();
        dylink::printf("%s\n", filepath);
        return 1;
    }

    int process() override {
        _MM_hidden::dx->dev->Clear(
            0, nullptr, D3DCLEAR_TARGET,
            D3DCOLOR_XRGB(0, 40, 100), 1.0f, 0
        );
        _MM_hidden::dx->dev->BeginScene();
        _MM_hidden::s->draw();
        _MM_hidden::dx->dev->EndScene();
        _MM_hidden::dx->dev->Present(nullptr, nullptr, nullptr, nullptr);
        return 1;
    }

    void destroy() override {
        _MM_hidden::s->destroy();
    }
};

#endif //THE_BOAT_MAIN_MENU_H
