//
// Created by xinitrix on 30.12.2026.
//

#define STB_IMAGE_IMPLEMENTATION
#include "Sprite.h"
#include "dylink.h"
#include "gdiplus.h"

void Sprite::init(std::string_view p, LPDIRECT3DDEVICE9 d) {
    dev = d;

    wchar_t wpath[MAX_PATH] = {0};
    int len = MultiByteToWideChar(
        CP_UTF8, 0, p.data(), (int)p.size(), wpath, MAX_PATH - 1
    );
    if (len <= 0) return;
    Gdiplus::Bitmap plus_bmp(wpath);

    HBITMAP bmp = nullptr;
    plus_bmp.GetHBITMAP(Gdiplus::Color(0, 0, 0, 0), &bmp);
    if (!bmp) {
        dylink::printf("LoadImageA failed! err=%lu, path='%.*s'\n",
               GetLastError(), (int)p.size(), p.data());
        return;
    }
    dylink::printf("12");

    DIBSECTION ds;
    auto dib = GetObjectA(bmp, sizeof(ds), &ds);
    if (ds.dsBm.bmBitsPixel != 32) {
        DeleteObject(bmp);
        return;
    };
    width = ds.dsBm.bmWidth;
    height = abs(ds.dsBm.bmHeight);
    int width_bytes = ds.dsBm.bmWidthBytes;
    raw_pixels = (uint8_t*)dylink::malloc(width_bytes*height);
    dylink::memcpy(raw_pixels, ds.dsBm.bmBits, width_bytes*height);
    DeleteObject(bmp);

    dev->CreateTexture(
        width,
        height,
        1,
        0,
        D3DFMT_A8R8G8B8,
        D3DPOOL_MANAGED,
        &texture,
        nullptr
    );

    if (!texture) {
        dylink::free(raw_pixels);
        return;
    }
    D3DLOCKED_RECT rect;
    texture->LockRect(0, &rect, nullptr, 0);
    auto dst = (uint8_t*)rect.pBits;
    for (int y = 0; y < height; y++) {
        int src_y = height - 1 - y;
        // потому что bmp хранит картинку вверх ногами
        dylink::memcpy(dst + y * rect.Pitch, raw_pixels + src_y * width_bytes, width_bytes);
    }
    texture->UnlockRect(0);
    isInit = true;
}

void Sprite::init(uint8_t* pixels, int w, int h, LPDIRECT3DDEVICE9 d) {
    dev = d;
    width = w;
    height = h;
    int width_bytes = 4 * w;
    raw_pixels = (uint8_t*)dylink::malloc(width_bytes * height);

    dylink::memcpy(raw_pixels, pixels, width_bytes * height);

    HRESULT hr = dev->CreateTexture(
        width, height, 1, 0,
        D3DFMT_A8R8G8B8, D3DPOOL_MANAGED,
        &texture, nullptr
    );

    if (FAILED(hr) || !texture) {
        dylink::free(raw_pixels);
        return;
    }

    D3DLOCKED_RECT rect;
    texture->LockRect(0, &rect, nullptr, 0);
    auto dst = (uint8_t*)rect.pBits;
    for (int y = 0; y < height; y++) {
        int src_y = height - 1 - y;
        dylink::memcpy
        (
            dst + y * rect.Pitch,
            raw_pixels + src_y * width_bytes,
            width_bytes
        );
    }
    texture->UnlockRect(0);
    isInit = true;
}

// функция ожидает что новые значения уже будут применены
// изменение при неизменном размере
void Sprite::update() {
    int width_bytes = 4 * width;
    D3DLOCKED_RECT rect;
    texture->LockRect(0, &rect, nullptr, 0);
    auto dst = (uint8_t*)rect.pBits;
    for (int y = 0; y < height; y++) {
        int src_y = height - 1 - y;
        dylink::memcpy
        (
            dst + y * rect.Pitch,
            raw_pixels + src_y * width_bytes,
            width_bytes
        );
    }
    texture->UnlockRect(0);
    isInit = true;
}

void Sprite::recreate(uint8_t* pixels, int w, int h) {
    isInit = false;
    if (texture) {
        texture->Release();
        texture = nullptr;
    }
    if (raw_pixels) {
        dylink::free(raw_pixels);
        raw_pixels = nullptr;
    }

    if (!dev || !pixels || w <= 0 || h <= 0) return;

    width = w;
    height = h;
    int width_bytes = 4 * width;
    size_t size = (size_t)width_bytes * (size_t)height;

    raw_pixels = (uint8_t*)dylink::malloc(size);
    if (!raw_pixels) return;
    dylink::memcpy(raw_pixels, pixels, size);

    HRESULT hr = dev->CreateTexture(
        width, height, 1, 0,
        D3DFMT_A8R8G8B8, D3DPOOL_MANAGED,
        &texture, nullptr
    );

    if (FAILED(hr) || !texture) {
        dylink::free(raw_pixels);
        raw_pixels = nullptr;
        return;
    }

    D3DLOCKED_RECT rect;
    if (SUCCEEDED(texture->LockRect(0, &rect, nullptr, 0))) {
        auto dst = (uint8_t*)rect.pBits;
        for (int y = 0; y < height; y++) {
            int src_y = height - 1 - y;
            dylink::memcpy(
                dst + y * rect.Pitch,
                raw_pixels + src_y * width_bytes,
                width_bytes
            );
        }
        texture->UnlockRect(0);
        isInit = true;
    }
}


void Sprite::draw() {
    if (!isInit) return;

    dev->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    dev->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    dev->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);

    dev->SetRenderState(D3DRS_LIGHTING, FALSE);
    dev->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    dev->SetFVF(D3DFVF_XYZ | D3DFVF_TEX1);
    dev->SetTexture(0, texture);
    dev->SetTransform(D3DTS_WORLD, &world);

    dev->DrawPrimitiveUP(
        D3DPT_TRIANGLESTRIP,
        2,
        vertices,
        sizeof(SpriteVertex)
    );
}

void Sprite::rotate(float angle) {
    if (!isInit) return;
    rotation = MatrixRotationZ(angle);
    world = MatrixMultiply(rotation, transform);
}

void Sprite::translate(float x, float y, float z) {
    if (!isInit) return;
    transform = MatrixTranslation(x, y, z);
    world = MatrixMultiply(rotation, transform);
}

void Sprite::destroy() const {
    if (!isInit) return;
    texture->Release();
    dylink::free(raw_pixels);
}
