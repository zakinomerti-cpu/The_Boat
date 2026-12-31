//
// Created by xinitrix on 30.12.2026.
//

#include "FileBuffer.h"
#include <utility>
#include <string_view>
#include "dylink.h"

FileBuffer::FileBuffer(std::string_view file_path) : path_(file_path) {
    FILE* file = dylink::fopen(file_path.data(), "rb");
    if (!file) {
        return;
    }

    dylink::fseek(file, 0, SEEK_END);
    long pos = dylink::ftell(file);
    dylink::fseek(file, 0, SEEK_SET);

    if (pos > 0) {
        size_ = static_cast<size_t>(pos);
        buffer_ = static_cast<char*>
        (dylink::malloc(size_));
        if (buffer_) {
            size_t read = dylink::fread
            (buffer_, 1, size_, file);
            if (read != size_) {
                dylink::free(buffer_);
                buffer_ = nullptr;
                size_ = 0;
            }
        }
        else { size_ = 0; }
    }
    dylink::fclose(file);
}

FileBuffer::~FileBuffer() {
    dylink::free(buffer_);
}

FileBuffer::FileBuffer(const FileBuffer& other) : path_(other.path_) {
    if (other.buffer_ && other.size_ > 0) {
        buffer_ = static_cast<char*>(dylink::malloc(other.size_));
        if (buffer_) {
            dylink::memcpy(buffer_, other.buffer_, other.size_);
            size_ = other.size_;
        }
    }
}
FileBuffer& FileBuffer::operator=(const FileBuffer& other) {
    if (this == &other) {
        return *this;
    }
    FileBuffer temp(other);
    swap(*this, temp);
    return *this;
}
FileBuffer::FileBuffer(FileBuffer&& other) noexcept
    : buffer_(std::exchange(other.buffer_, nullptr)),
      size_(std::exchange(other.size_, 0)),
      path_(std::exchange(other.path_, {})) {}
FileBuffer& FileBuffer::operator=(FileBuffer&& other) noexcept {
    if (this != &other) {
        dylink::free(buffer_);
        buffer_ = std::exchange(other.buffer_, nullptr);
        size_ = std::exchange(other.size_, 0);
        path_ = std::exchange(other.path_, {});
    }
    return *this;
}

FileBuffer::operator bool() const noexcept {
    return buffer_ != nullptr;
}

const char* FileBuffer::data() const noexcept { return buffer_; }
size_t FileBuffer::size() const noexcept { return size_; }

void FileBuffer::swap(FileBuffer& a, FileBuffer& b) noexcept {
    using std::swap;
    swap(a.buffer_, b.buffer_);
    swap(a.size_, b.size_);
    swap(a.path_, b.path_);
}