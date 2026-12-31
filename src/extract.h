//
// Created by xinitrix on 31.12.2026.
//

#ifndef THE_BOAT_EXTRACT_H
#define THE_BOAT_EXTRACT_H
#include <cstddef>
#include <windows.h>
#include <stdint.h>
#include <cstdio>
#include "dylink.h"

extern "C" {
#include "minlzma.h"
}

inline int get_extracted_size(const char* payload, size_t size) {
    uint32_t out_size = 0;
    if (!XzDecode((uint8_t*)payload, size, nullptr, &out_size)) {
        return -1;
    }
    return (int)out_size;
}

//вовзращает сколько записал
inline int extract_to_memory
(
    const char* payload,
    size_t size,
    char** out_buffer,
    size_t out_buffer_size
)
{

    uint32_t out_size = 0;
    if (!XzDecode((uint8_t*)payload, size, nullptr, &out_size)) {
        return false;
    }
    if (out_buffer_size <= out_size) return 0;

    if (!XzDecode((uint8_t*)payload, size, (uint8_t*)&out_buffer, &out_size)) {
        return -1;
    }

    return out_size;
}

inline bool extract_to_temp
(
    const char* payload,
    size_t size,
    const char* filename,
    char** out_filepath
)
{
    char temp_dir[MAX_PATH];
    char out_file_path[MAX_PATH];

    uint32_t out_size = 0;
    if (!XzDecode((uint8_t*)payload, size, nullptr, &out_size)) {
        return false;
    }

    auto out_buf = (uint8_t*)dylink::malloc(out_size);
    if (!out_buf) return false;

    if (!XzDecode((uint8_t*)payload, size, out_buf, &out_size)) {
        dylink::free(out_buf);
        return false;
    }

    const char* temp_env = getenv("TEMP");
    if (!temp_env) temp_env = getenv("TMP");
    if (!temp_env) temp_env = ".";

    dylink::sprintf(temp_dir, "%s\\The_Boat", temp_env);
    CreateDirectoryA(temp_dir, nullptr);
    dylink::sprintf(out_file_path, "%s\\%s", temp_dir, filename);

    FILE* f = dylink::fopen(out_file_path, "wb");
    if (!f) {
        dylink::free(out_buf);
        return false;
    }

    dylink::fwrite(out_buf, 1, out_size, f);
    dylink::fclose(f);
    dylink::free(out_buf);

    if (out_filepath) memcpy(out_filepath, out_file_path, dylink::strlen(out_file_path));

    return true;
}


#endif //THE_BOAT_EXTRACT_H
