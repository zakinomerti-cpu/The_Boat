//
// Created by xinitrix on 30.12.2026.
//

#include "memory.h"
#include "dylink.h"

void* operator new(size_t size) {
    return dylink::malloc(size);
}

void* operator new[](size_t size) {
    return dylink::malloc(size);
}

void operator delete(void* ptr) noexcept {
    dylink::free(ptr);
}

void operator delete[](void* ptr) noexcept {
    dylink::free(ptr);
}

void operator delete(void* ptr, size_t) noexcept {
    dylink::free(ptr);
}

void operator delete[](void* ptr, size_t) noexcept {
    dylink::free(ptr);
}
