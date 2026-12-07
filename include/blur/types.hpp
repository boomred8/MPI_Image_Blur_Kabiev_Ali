#pragma once
#include <complex>
#include <vector>
namespace blur {
using C = std::complex<double>;
struct Image { int width=0, height=0, maxval=255; std::vector<int> pixels; };
struct StripLayout { std::vector<int> counts, offsets; int start=0, rows=0; };
}
