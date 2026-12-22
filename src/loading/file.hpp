#pragma once

#include <cstdint>
#include <filesystem>

enum class Format {
  Unknown,
  SafeTensors,
  GGUF,
  PyTorchZip,
  Numpy,
  HDF5,
  ONNX
};

bool file_exists(const std::filesystem::path& file_path);
Format detectFile(const std::filesystem::path& file_path);
std::uintmax_t file_size(const std::filesystem::path& file_path);
