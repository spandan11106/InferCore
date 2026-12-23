#pragma once

#include "map.hpp"
#include <span>
#include <string_view>

std::string_view getModelMetadata(const MapFile& mapped);
std::span<const float> loadModelWeights(const MapFile& mapped);
