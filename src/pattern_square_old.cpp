#include "pattern_square_old.hh"

#include <iostream>

int Square_old::get_density()
{
    return density_;
}

int Square_old::get_space()
{
    return space_;
}

void Square_old::set_density(int density)
{
    density_ = density;
}

void Square_old::set_space(int space)
{
    space_ = space;
}

std::vector<int> Square_old::get_tones()
{
    std::vector<int> tones = {};

    //int length = space_ * 2 + density_;
    int length = space_ + density_;

    std::vector<uint8_t> tone_line;
    for (int y = 0; y < length; y++)
    {
        for (int x = 0; x < length; x++)
            tones.push_back(255);
    }

    for (int y = 0; y < density_; y++)
    {
        for (int x = 0; x < density_; x++)
        {
            tones[(length*space_) + (y*length) + (space_+x)] = 0;
        }
    }

    return tones;

}

std::vector<int> Square_old::get_tones_inverted()
{
    std::vector<int> tones = {};

    //int length = space_ * 2 + density_;
    int length = space_ + density_;

    std::vector<uint8_t> tone_line;
    for (int y = 0; y < length; y++)
    {
        for (int x = 0; x < length; x++)
            tones.push_back(0);
    }

    for (int y = 0; y < density_; y++)
    {
        for (int x = 0; x < density_; x++)
        {
            tones[(length*space_) + (y*length) + (space_+x)] = 255;
        }
    }

    return tones;

}

tifo::rgb24_image *Square_old::get_tone(int width, int height)
{
    tifo::rgb24_image *tone = new tifo::rgb24_image(width, height);

    std::vector<int> tones = get_tones();

    int tones_length = space_ + density_;

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int tone_x = x % tones_length;
            int tone_y = y % tones_length;

            tone->pixels[width*(y*3) + (x*3)] = tones[tones_length * tone_y + tone_x];
            tone->pixels[width*(y*3) + (x*3)+1] = tones[tones_length * tone_y + tone_x];
            tone->pixels[width*(y*3) + (x*3)+2] = tones[tones_length * tone_y + tone_x];
        }

    }

    return tone;


}

Mat Square_old::get_pattern(Mat* rgb_image)
{
    Mat halftone = Mat::zeros(rgb_image->size(), rgb_image->type());

    std::vector<int> pattern = get_tones();
    int tones_length = space_ + density_;

    for (int y = 0; y < rgb_image->rows; y++)
    {
        for (int x = 0; x < rgb_image->cols; x++)
        {
            int pattern_x = x % tones_length;
            int pattern_y = y % tones_length;
            pattern_x = pattern_x;
            pattern_y = pattern_y;

            halftone.data[rgb_image->cols * y + x] = pattern[tones_length * pattern_y + pattern_x];
        }
    }

    return halftone;
}
Mat Square_old::get_pattern_inverted(Mat* rgb_image)
{
    Mat halftone = Mat::zeros(rgb_image->size(), rgb_image->type());

    std::vector<int> pattern = get_tones_inverted();
    int tones_length = space_ + density_;

    for (int y = 0; y < rgb_image->rows; y++)
    {
        for (int x = 0; x < rgb_image->cols; x++)
        {
            int pattern_x = x % tones_length;
            int pattern_y = y % tones_length;
            pattern_x = pattern_x;
            pattern_y = pattern_y;

            halftone.data[rgb_image->cols * y + x] = pattern[tones_length * pattern_y + pattern_x];
        }
    }

    return halftone;
}
