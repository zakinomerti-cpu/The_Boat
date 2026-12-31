//
// Created by xinitrix on 30.12.2026.
//

#ifndef THE_BOAT_MATRIX_H
#define THE_BOAT_MATRIX_H

#include <d3dx9.h>

inline D3DMATRIX MatrixIdentity() {
    D3DMATRIX m = {};
    m._11 = m._22 = m._33 = m._44 = 1.0f;
    return m;
}

inline D3DMATRIX MatrixTranslation
(const float x, const float y, const float z)
{
    D3DMATRIX m = MatrixIdentity();
    m._11 = x;
    m._22 = y;
    m._33 = z;
    m._44 = 1.0f;
    return m;
}

inline D3DMATRIX MatrixRotationZ(float angle) {
    D3DMATRIX m = MatrixIdentity();
    float c = std::cos(angle);
    float s = std::sin(angle);
    m._11 =  c; m._12 = s;
    m._21 = -s; m._22 = c;
    return m;
}

inline D3DMATRIX MatrixMultiply(const D3DMATRIX& a, const D3DMATRIX& b) {
    D3DMATRIX res = {};
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            res.m[i][j] = a.m[i][0] * b.m[0][j] +
                          a.m[i][1] * b.m[1][j] +
                          a.m[i][2] * b.m[2][j] +
                          a.m[i][3] * b.m[3][j];
        }
    }
    return res;
}

#endif //THE_BOAT_MATRIX_H
