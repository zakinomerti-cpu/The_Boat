//
// Created by xinitrix on 30.12.2026.
//

#ifndef THE_BOAT_MEMORY_H
#define THE_BOAT_MEMORY_H

#include <cstddef>

void* operator new(size_t);
void* operator new[](size_t);
void operator delete(void*) noexcept;
void operator delete[](void*) noexcept;
void operator delete(void*, size_t) noexcept;
void operator delete[](void*, size_t) noexcept;

#endif //THE_BOAT_MEMORY_H
