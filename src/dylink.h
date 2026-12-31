//
// Created by xinitrix on 30.12.2026.
//

#ifndef THE_BOAT_DYLINK_H
#define THE_BOAT_DYLINK_H

#pragma once
#include <cstdio>

#define imp __declspec(dllimport)
namespace dylink {
    extern "C" {
    imp int printf(const char*, ...);
    imp FILE* fopen(const char*, const char*);
    imp int fseek(FILE*, long, int);
    imp long ftell(FILE*);
    imp void* malloc(size_t);
    imp void free(void*);
    imp size_t fread(void*, int, long, FILE*);
    imp void fclose(void*);
    imp void* memcpy(void*, const void*, size_t);
    imp void exit(int);
    }
}

#endif //THE_BOAT_DYLINK_H
