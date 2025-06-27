#pragma once

#include "image.hh"

#include <vector>

tifo::rgb24_image *get_gray_rgb(tifo::rgb24_image* rgb24_image);
tifo::rgb24_image *posterization(tifo::rgb24_image* rgb24_image);

std::vector<tifo::rgb24_image*> separate_tones(tifo::rgb24_image* rgb24_image);
