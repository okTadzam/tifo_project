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
    std::vector<int> values = {255, 179, 128, 45, 0};

    tifo::rgb24_image *posterized = new tifo::rgb24_image(rgb24_image->sx, rgb24_image->sy);

    for (int i = 0; i < rgb24_image->length; ++i) {
        //if (rgb24_image->pixels[i] > values[2])
        //    posterized->pixels[i]=255;
        //else if (rgb24_image->pixels[i] > values[1])
        //    posterized->pixels[i] = 255.0 * 0.80;
        //else if (rgb24_image->pixels[i] > values[0])
        //    posterized->pixels[i] = 255.0 * 0.4;
        //else
        //    posterized->pixels[i] = 255.0 * 0.00;
        if (rgb24_image->pixels[i] > 255.f * 0.90)
            posterized->pixels[i] = values[0];
        else if (rgb24_image->pixels[i] > values[1])
            posterized->pixels[i] = values[1];
        else if (rgb24_image->pixels[i] > values[2])
            posterized->pixels[i] = values[2];
        else if (rgb24_image->pixels[i] > values[3])
            posterized->pixels[i] = values[3];
        else
            posterized->pixels[i] = values[4];
    }

    return posterized;
}

std::vector<tifo::rgb24_image*> separate_tones(tifo::rgb24_image* rgb24_image)
{
    std::vector<tifo::rgb24_image*> tones = {};
    //std::vector<double> values = {255.0 * 0.80, 255.0 * 0.4, 0.0};
    std::vector<double> values = {179, 128, 45};

    tifo::rgb24_image *half_tone;
    for (double value : values)
    {
        half_tone = new tifo::rgb24_image(rgb24_image->sx, rgb24_image->sy);
        for(int i = 0; i < rgb24_image->length; i++)
        {
            if (rgb24_image->pixels[i] == value)
                half_tone->pixels[i] = value;
            else
                half_tone->pixels[i] = 255;

        }
        tones.push_back(half_tone);
    }

    return tones;
}
