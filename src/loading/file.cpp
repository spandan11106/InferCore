#include "file.hpp"

#include <algorithm>
#include <cctype>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>

bool file_exists(const std::filesystem::path& file_path) {
  std::error_code ec;
  return std::filesystem::exists(file_path, ec) &&
         std::filesystem::is_regular_file(file_path, ec);
}

Format detectFile(const std::filesystem::path& file_path) {
  if (!file_exists(file_path)) return Format::Unknown;

  std::error_code ec;
  auto sz = std::filesystem::file_size(file_path, ec);
  if (ec || sz < 16) return Format::Unknown;

  std::ifstream file(file_path, std::ios::binary);
  if (!file.is_open()) return Format::Unknown;

  uint8_t header[16] = {0};
  file.read(reinterpret_cast<char*>(header), sizeof(header));
  if (file.gcount() < 16) return Format::Unknown;

  std::string ext = file_path.extension().string();
  std::transform(ext.begin(), ext.end(), ext.begin(),
                 [](unsigned char c) { return std::tolower(c); });

  if (std::memcmp(header, "GGUF", 4) == 0)
    return Format::GGUF;

  if (header[0] == 0x93 && std::memcmp(header + 1, "NUMPY", 5) == 0)
    return Format::Numpy;

  const uint8_t hdf5Sig[8] = {0x89, 0x48, 0x44, 0x46, 0x0D, 0x0A, 0x1A, 0x0A};
  if (std::memcmp(header, hdf5Sig, 8) == 0)
    return Format::HDF5;

  if ((ext == ".pt" || ext == ".pth" || ext == ".bin") &&
      header[0] == 0x50 && header[1] == 0x4B &&
      header[2] == 0x03 && header[3] == 0x04)
    return Format::PyTorchZip;

  if (ext == ".safetensors" && header[8] == '{') {
    uint64_t jsonLen = 0;
    std::memcpy(&jsonLen, header, sizeof(uint64_t));
    if (jsonLen > 0 && jsonLen < sz)
      return Format::SafeTensors;
  }

  if (ext == ".onnx") return Format::ONNX;

  return Format::Unknown;
}

std::uintmax_t file_size(const std::filesystem::path& file_path) {
  if (detectFile(file_path) == Format::Unknown) {
    std::cerr << "Error: Unsupported or invalid file\n";
    return 0;
  }

  std::error_code ec;
  auto bytes = std::filesystem::file_size(file_path, ec);
  if (ec) {
    std::cerr << "Error: " << ec.message() << "\n";
    return 0;
  }

  return bytes;
}
