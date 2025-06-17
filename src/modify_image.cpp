#include "modify_image.hh"

#include <vector>

tifo::rgb24_image *get_gray_rgb(tifo::rgb24_image* rgb24_image)
{
    tifo::rgb24_image *image = new tifo::rgb24_image(rgb24_image->sx, rgb24_image->sy);

    for (int i = 0; i < rgb24_image->length; i += 3)
    {
        image->pixels[i] = rgb24_image->pixels[i] * 0.114
                           + rgb24_image->pixels[i+1] * 0.587
                           + rgb24_image->pixels[i+2] * 0.299;

        image->pixels[i+1] = rgb24_image->pixels[i] * 0.114
                           + rgb24_image->pixels[i+1] * 0.587
                           + rgb24_image->pixels[i+2] * 0.299;

        image->pixels[i+2] = rgb24_image->pixels[i] * 0.114
                           + rgb24_image->pixels[i+1] * 0.587
                           + rgb24_image->pixels[i+2] * 0.299;
    }

    return image;
}

tifo::rgb24_image *posterization(tifo::rgb24_image* rgb24_image)
{
    std::vector<double> values = {255.f * 0.25, 255.f * 0.55, 255.f * 0.85};
    tifo::rgb24_image *posterized = new tifo::rgb24_image(rgb24_image->sx, rgb24_image->sy);

    for (int i = 0; i < rgb24_image->length; ++i) {
        if (rgb24_image->pixels[i] > values[2])
            posterized->pixels[i]=255;
        else if (rgb24_image->pixels[i] > values[1])
            posterized->pixels[i] = 255 * 0.80;
        else if (rgb24_image->pixels[i] > values[0])
            posterized->pixels[i] = 255 * 0.50;
        else
            posterized->pixels[i] = 255 * 0.30;
    }

    return posterized;
}
