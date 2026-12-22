#include "file.hpp"
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <string>

auto file_exists(const std::filesystem::path& file_path) {
  std::error_code ec;
  return std::filesystem::exists(file_path, ec) &&
    std::filesystem::is_regular_file(file_path, ec);
}

auto detectFile(const std::filesystem::path& file_path) {
  std::error_code ec;
  if(!file_exists(file_path)) return Format::Unknown;

  if (std::filesystem::file_size(file_path, ec) < 16)
    return Format::Unknown;

  std::ifstream file(file_path, std::ios::binary);
  if (!file.is_open()) return Format::Unknown;

  uint8_t header[16] = {0};
  file.read(reinterpret_cast<char*>(header), sizeof(header));
  if(file.gcount() < 16) return Format::Unknown;

  std::string ext = file_path.extension().string();
  std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

  if(std::memcmp(header, "GGUF", 4) == 0)
      return Format::GGUF;

  if(header[0] == 0x93 && std::memcmp(header+1, "NUMPY", 5) == 0)
      return Format::Numpy;

  const uint8_t hdf5Sig[8] =
      {0x89, 0x48, 0x44, 0x46, 0x0D, 0x0A, 0x1A, 0x0A};
  if(std::memcmp(header, hdf5Sig, 8) == 0)
      return Format::HDF5;

  if((ext == ".pt" || ext == ".pth" || ext == ".bin") &&
      header[0] == 0x50 && header[1] == 0x4B &&
      header[2] == 0x03 && header[3] == 0x04)
      return Format::PyTorchZip;

  if(ext == ".safetensors" && header[8] == '{'){
      uint64_t jsonLen = 0;
      std::memcpy(&jsonLen, header, sizeof(uint64_t));
      if(jsonLen > 0 && jsonLen < std::filesystem::file_size(file_path, ec))
          return Format::SafeTensors;
  }

  if(ext == ".onnx") return Format::ONNX;

  return Format::Unknown;
}

auto file_size(const std::filesystem::path& file_path) {
    std::error_code ec;
    if(detectFile(file_path) == Format::Unknown)
        std::cerr << "Error : Unsupported file" << "\n";

    auto bytes = std::filesystem::file_size(file_path, ec);

    if (ec) {
        std::cerr << "Error: " << ec.message() << "\n";
        return (uintmax_t)1;
    }

    return bytes;
}
