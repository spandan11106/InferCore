#include "load.hpp"
#include "file.hpp"
#include "parser.hpp"
#include <utility>

LoadedModel loadModel(const std::filesystem::path& file_path, bool sequential) {
    uintmax_t file_size = filesize(file_path);

    MapFile mapped(file_path, file_size, sequential);

    std::string_view metadata = getModelMetadata(mapped);
    std::span<const float> weights = loadModelWeights(mapped);

    return LoadedModel{
        std::move(mapped),
        metadata,
        weights
    };
}
