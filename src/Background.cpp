//
// Created by xinitrix on 30.12.2026.
//

#include "Background.h"
#include "FastRandom.h"

void Background::recreate(int new_width, int new_height) {
    int star_count = abs(sqrt(new_width*0.1))*new_height*0.01;
    if (!isInit) return;
    auto image = new uint8_t[new_width * new_height * 4];
    for (int y = 0; y < new_height; y++) {
        for (int x = 0; x < new_width; x++) {
            int b = (y * new_width + x) * 4;
            image[b+0] = BKG_COLOR;
            image[b+1] = BKG_COLOR;
            image[b+2] = BKG_COLOR;
            image[b+3] = 255;
        }
    }

    FastRandom rng;
    rng.seed();
    for(int i = 0; i < star_count; i++) {
        int x = rng.range(4, new_width-4);
        int y = rng.range(4, new_height-4);
        int r = RADIUS;
        int b = (y * new_width + x) * 4;
        memset(image+b, 255, 16);
        memset(image+b+new_width*1, 255, 16);
        memset(image+b+new_width*2, 255, 16);
        memset(image+b+new_width*3, 255, 16);
        memset(image+b+new_width*4, 255, 16);
    }

    sprite.recreate(image, new_width, new_height);
    width=new_width;
    height=new_height;
    delete[] image;

}

void Background::init(int w, int h, LPDIRECT3DDEVICE9 d) {
    dev = d;
    auto image = new uint8_t[w * h * 4];
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            int b = (y * w + x) * 4;
            image[b+0] = BKG_COLOR;
            image[b+1] = BKG_COLOR;
            image[b+2] = BKG_COLOR;
            image[b+3] = 255;
        }
    }
    sprite.init(image, w, h, dev);
    free(image);
    isInit = true;
}

void Background::draw() noexcept {
    if (!isInit) return;
    sprite.draw();
}

void Background::destroy() noexcept {
    if (!isInit) return;
    sprite.destroy();
}