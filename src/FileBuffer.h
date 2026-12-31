//
// Created by xinitrix on 30.12.2026.
//

#ifndef THE_BOAT_FILEBUFFER_H
#define THE_BOAT_FILEBUFFER_H

#include <string_view>

class FileBuffer {
public:
	explicit FileBuffer(std::string_view file_path);
	~FileBuffer();

	FileBuffer(const FileBuffer& other);
	FileBuffer& operator=(const FileBuffer& other);
	FileBuffer(FileBuffer&& other) noexcept;
	FileBuffer& operator=(FileBuffer&& other) noexcept;
	explicit operator bool() const noexcept;

	[[nodiscard]] const char* data() const noexcept;
	[[nodiscard]] size_t size() const noexcept;

private:
	static void swap(FileBuffer& a, FileBuffer& b) noexcept;
	char* buffer_ = nullptr;
	size_t size_ = 0;
	std::string_view path_{};
};


#endif //THE_BOAT_FILEBUFFER_H
