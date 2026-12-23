#include "parser.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <stdexcept>

namespace {
size_t getAlignedWeightsOffset(const MapFile& mapped, uint64_t& out_json_len) {
    const uint8_t* base = mapped.data();
    size_t total_bytes = mapped.size();

    if (total_bytes < sizeof(uint64_t)) {
        throw std::runtime_error("File too small for header");
    }

    uint64_t json_len = 0;
    std::memcpy(&json_len, base, sizeof(uint64_t));

    size_t offset = sizeof(uint64_t);
    if (json_len > total_bytes - offset) {
        throw std::runtime_error("Truncated JSON header");
    }

    out_json_len = json_len;
    offset += static_cast<size_t>(json_len);

    size_t alignment = alignof(float);
    size_t remainder = offset % alignment;
    if (remainder != 0) {
        offset += (alignment - remainder);
    }

    if (offset > total_bytes) {
        throw std::runtime_error("Corrupted file alignment past EOF");
    }

    return offset;
}
}

std::string_view getModelMetadata(const MapFile& mapped) {
    uint64_t json_len = 0;
    getAlignedWeightsOffset(mapped, json_len);

    const char* json_start = reinterpret_cast<const char*>(mapped.data() + sizeof(uint64_t));
    return std::string_view{json_start, static_cast<size_t>(json_len)};
}

std::span<const float> loadModelWeights(const MapFile& mapped) {
    uint64_t json_len = 0;
    size_t weights_offset = getAlignedWeightsOffset(mapped, json_len);

    size_t remaining_bytes = mapped.size() - weights_offset;
    size_t num_floats = remaining_bytes / sizeof(float);

    const auto* weights_ptr = reinterpret_cast<const float*>(mapped.data() + weights_offset);
    return std::span<const float>{weights_ptr, num_floats};
}
