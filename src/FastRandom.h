//
// Created by xinitrix on 30.12.2026.
//

#ifndef THE_BOAT_FASTRANDOM_H
#define THE_BOAT_FASTRANDOM_H

#include <cstdint>
#include <windows.h>

/*
Generated with google ai search. I have no idea
how it works, but it works
*/
struct FastRandom {
    uint64_t state;

    void seed() noexcept {
        LARGE_INTEGER qpc{};
        QueryPerformanceCounter(&qpc);

        uint64_t s = static_cast<uint64_t>(qpc.QuadPart);
        s ^= static_cast<uint64_t>(GetTickCount()) << 32;
        s ^= static_cast<uint64_t>(GetCurrentProcessId()) << 16;
        s ^= static_cast<uint64_t>(GetCurrentThreadId());

        state = (s != 0) ? s : 0x9E3779B97F4A7C15ULL;
    }

    uint64_t next() noexcept {
        uint64_t x = state;
        x ^= x >> 12;
        x ^= x << 25;
        x ^= x >> 27;
        state = x;
        return x * 0x2545F4914F6CDD1DULL;
    }

    int range(int min, int max) noexcept {
        uint32_t span = static_cast<uint32_t>(max - min + 1);
        uint32_t r = static_cast<uint32_t>(next() >> 32);
        return min + static_cast<int>((static_cast<uint64_t>(r) * span) >> 32);
    }

    float next_float() noexcept {
        return (next() >> 40) * (1.0f / 16777216.0f);
    }
};

#endif //THE_BOAT_FASTRANDOM_H
