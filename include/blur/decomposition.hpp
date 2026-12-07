#pragma once
#include "blur/types.hpp"
namespace blur {
StripLayout split_rows(int width, int height, int processes, int rank);
}
