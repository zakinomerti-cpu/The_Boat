//
// Created by xinitrix on 30.12.2026.
//

#ifndef THE_BOAT_DYLINK_H
#define THE_BOAT_DYLINK_H

#pragma once
#include <cstdio>
#include <cstddef>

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
    imp int sprintf(char *buffer, const char *format, ...);
    size_t fwrite(const void *buffer, size_t size, size_t count, FILE *stream);
    size_t strlen(const char*);
    void *memset(void *dest, int ch, size_t count);
    }
}

#endif //THE_BOAT_DYLINK_H
