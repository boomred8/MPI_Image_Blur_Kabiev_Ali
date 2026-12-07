#pragma once
#include "blur/types.hpp"
namespace blur {
void low_pass(std::vector<C>& spectrum, int width, int height,
              int start, int rows, double cutoff);
}
