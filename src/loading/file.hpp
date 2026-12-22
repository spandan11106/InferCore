#pragma once

#include <filesystem>
#include <iostream>
#include <algorithm>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

enum class Format {
  Unknown,
  SafeTensors,
  GGUF,
  PyTorchZip,
  Numpy,
  HDF5,
  ONNX
};
