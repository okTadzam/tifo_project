//************************************************
//*                                              *
//*   TP 1&2    (c) 2017 J. FABRIZIO             *
//*                                              *
//*                               LRDE EPITA     *
//*                                              *
//************************************************

#include "image.hh"
#include <cstdlib>

namespace tifo {

// gray8_image::gray8_image(int _sx, int _sy) {
//     sx = _sx;
//     sy = _sy;
// 
//     length = sx*sy;
//     pixels = (GRAY8)aligned_alloc(TL_IMAGE_ALIGNMENT, length);
// }
// 
// gray8_image::~gray8_image() {
//   free(pixels);
// }
// 
// const GRAY8& gray8_image::get_buffer() const {
//     return pixels;
// }
// 
// GRAY8& gray8_image::get_buffer() {
//     return pixels;
// }

rgb24_image::rgb24_image(int _sx, int _sy) {
    sx = _sx;
    sy = _sy;

    length = sx*sy*3;
    pixels = static_cast<RGB8>(aligned_alloc(TL_IMAGE_ALIGNMENT, length));
}

rgb24_image::~rgb24_image() {
  free(pixels);
}

const RGB8& rgb24_image::get_buffer() const {
    return pixels;
}

RGB8& rgb24_image::get_buffer() {
    return pixels;
}

void rgb24_image::rgb_to_gray() {
    for (int i = 0; i < length; i += 3)
    {
        pixels[i] = pixels[i] * 0.114 + pixels[i+1] * 0.587 + pixels[i+2] * 0.299;
        pixels[i + 1] = pixels[i] * 0.114 + pixels[i+1] * 0.587 + pixels[i+2] * 0.299;
        pixels[i + 2] = pixels[i] * 0.114 + pixels[i+1] * 0.587 + pixels[i+2] * 0.299;
    }
}

}
