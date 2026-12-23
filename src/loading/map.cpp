#include "map.hpp"

#include <fcntl.h>
#include <stdexcept>
#include <string>
#include <sys/mman.h>
#include <unistd.h>

MapFile::MapFile(const std::filesystem::path& file_path, uintmax_t file_size,
                 bool sequential)
    : size_(static_cast<size_t>(file_size)) {
    if (size_ == 0) {
        return;
    }

    std::string pathStr = file_path.string();
    int fd = ::open(pathStr.c_str(), O_RDONLY);
    if (fd == -1) {
        throw std::runtime_error("Failed to open file: " + pathStr);
    }

    void* addr = ::mmap(nullptr, size_, PROT_READ, MAP_PRIVATE, fd, 0);
    ::close(fd);

    if (addr == MAP_FAILED) {
        throw std::runtime_error("mmap failed for: " + pathStr);
    }

    data_ = static_cast<const uint8_t*>(addr);

    if (sequential) {
        ::madvise(addr, size_, MADV_SEQUENTIAL);
    } else {
        ::madvise(addr, size_, MADV_RANDOM);
    }
}

MapFile::~MapFile() {
    if (data_ != nullptr && size_ > 0) {
        ::munmap(const_cast<uint8_t*>(data_), size_);
    }
}

MapFile::MapFile(MapFile&& other) noexcept
    : data_(other.data_), size_(other.size_) {
    other.data_ = nullptr;
    other.size_ = 0;
}

MapFile& MapFile::operator=(MapFile&& other) noexcept {
    if (this != &other) {
        if (data_ != nullptr && size_ > 0) {
            ::munmap(const_cast<uint8_t*>(data_), size_);
        }
        data_ = other.data_;
        size_ = other.size_;
        other.data_ = nullptr;
        other.size_ = 0;
    }
    return *this;
}
