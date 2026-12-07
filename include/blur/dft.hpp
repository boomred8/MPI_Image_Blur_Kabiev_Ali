#pragma once
#include "blur/types.hpp"
namespace blur {
std::vector<C> roots(int n, bool inverse);
std::vector<C> transform(const std::vector<C>& local, int W, int H,
 int start, int rows, const std::vector<int>& counts, const std::vector<int>& offsets,
 const std::vector<C>& rw, const std::vector<C>& rh, bool inverse);
}
