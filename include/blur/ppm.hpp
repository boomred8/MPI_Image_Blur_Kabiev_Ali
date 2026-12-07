#pragma once
#include "blur/types.hpp"
#include <string>
namespace blur {
Image read_ppm(const std::string& path);
void write_ppm(const std::string& path, const Image& image);
}
