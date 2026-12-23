#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>

class MapFile {
private:
    const uint8_t* data_ = nullptr;
    size_t size_ = 0;

public:
    explicit MapFile(const std::filesystem::path& file_path, uintmax_t file_size,
                     bool sequential = true);
    ~MapFile();

    // Prevent copying
    MapFile(const MapFile&) = delete;
    MapFile& operator=(const MapFile&) = delete;

    // Allow moving
    MapFile(MapFile&& other) noexcept;
    MapFile& operator=(MapFile&& other) noexcept;

    // Accessors
    const uint8_t* data() const noexcept { return data_; }
    size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }
};
