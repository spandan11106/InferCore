#pragma once

#include "map.hpp"
#include <filesystem>
#include <span>
#include <string_view>

struct LoadedModel {
    MapFile mapping;
    std::string_view metadata;
    std::span<const float> weights;
};

LoadedModel loadModel(const std::filesystem::path& file_path, bool sequential = true);
