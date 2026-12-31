//
// Created by xinitrix on 30.12.2026.
//

#ifndef THE_BOAT_BACKGROUND_H
#define THE_BOAT_BACKGROUND_H

#include "Sprite.h"

#define STAR_COUNT 250
#define RADIUS 2


#define BKG_COLOR 30
struct Background {
    Sprite sprite;
    bool isInit = false;
    int width = 0, height = 0;
    LPDIRECT3DDEVICE9 dev = nullptr;

    void init(int w, int h, LPDIRECT3DDEVICE9 d);
    void recreate(int new_width, int new_height);

    void draw() noexcept;
    void destroy() noexcept;
};


#endif //THE_BOAT_BACKGROUND_H
