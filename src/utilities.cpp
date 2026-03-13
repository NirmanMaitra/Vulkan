#include "utilities.h"
#include "precompiled.h"
#include <fstream>

namespace veng {
  bool streq(gsl::czstring left, gsl::czstring right)
  {
    return std::strcmp(left, right) == 0;
  }

  std::vector<std::uint8_t> ReadFile(std::filesystem::path shader_path)
  {
    const bool path_exists = std::filesystem::exists(shader_path);
    if (!path_exists)
      return {};

    const bool isFile = std::filesystem::is_regular_file(shader_path);
     if(!isFile)
        return {};

     std::ifstream file(shader_path, std::ios::binary);
     if (!file.is_open())
       return {};

     const std::uint32_t file_size = std::filesystem::file_size(shader_path);
     std::vector<std::uint8_t> buffer(file_size);
     file.read(reinterpret_cast<char*>(buffer.data()), file_size);

     return buffer;
  }
}
