//
// Created by xinitrix on 30.12.2026.
//

#ifndef THE_BOAT_SPRITE_H
#define THE_BOAT_SPRITE_H

#include <cstdint>
#include <d3d9.h>
#include <string_view>
#include "matrix.h"

struct SpriteVertex {
    float x, y, z;
    float u, v;
};


struct Sprite {
    D3DMATRIX transform = MatrixIdentity();
    D3DMATRIX rotation = MatrixIdentity();
    D3DMATRIX world = MatrixIdentity();
    std::string_view path;
    bool isInit = false;
    int width = 0;
    int height = 0;
    uint8_t* raw_pixels = nullptr;
    IDirect3DTexture9* texture = nullptr;
    LPDIRECT3DDEVICE9 dev = nullptr;
    SpriteVertex vertices[4] = {
        { -1.0f, -1.0f, 0.0f, 0.0f, 1.0f },
        { -1.0f,  1.0f, 0.0f, 0.0f, 0.0f },
        {  1.0f, -1.0f, 0.0f, 1.0f, 1.0f },
        {  1.0f,  1.0f, 0.0f, 1.0f, 0.0f }
    };

    void init(std::string_view p, LPDIRECT3DDEVICE9 d);
    void init(uint8_t* pixels, int w, int h, LPDIRECT3DDEVICE9 d);
    void draw();
    void update();
    void recreate(uint8_t* pixels, int w, int h);
    void rotate(float angle);
    void translate(float x, float y, float z);
    void destroy() const;
};


#endif //THE_BOAT_SPRITE_H
