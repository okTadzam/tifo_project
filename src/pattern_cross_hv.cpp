#include "pattern_cross_hv.hh"

Mat CrossHV::get_pattern(Mat* src_image) const
{
    Mat halftone = Mat::zeros(src_image->size(), src_image->type());

    std::vector<int> pattern = get_tones();
    int tones_length = space_  * 2 + thickness_;

    for (int y = 0; y < src_image->rows; y++)
    {
        for (int x = 0; x < src_image->cols; x++)
        {
            int pattern_x = x % tones_length;
            int pattern_y = y % tones_length;
            halftone.data[src_image->cols * y + x] = pattern[tones_length * pattern_y + pattern_x];
        }
    }

    return halftone;
}

Mat CrossHV::get_pattern_inverted(Mat* src_image) const
{
    Mat halftone = Mat::zeros(src_image->size(), src_image->type());

    std::vector<int> pattern = get_tones_inverted();
    int tones_length = space_ + thickness_;

    for (int y = 0; y < src_image->rows; y++)
    {
        for (int x = 0; x < src_image->cols; x++)
        {
            int pattern_x = x % tones_length;
            int pattern_y = y % tones_length;
            halftone.data[src_image->cols * y + x] = pattern[tones_length * pattern_y + pattern_x];
        }
    }

    return halftone;
}

std::vector<int> CrossHV::get_tones() const
{
    int length = space_ * 2 + thickness_;
    std::vector<int> halftone(length * length, 0);

    for (int y = 0; y < space_; y++)
    {
        for (int x = 0;  x < space_; x++)
        {
            halftone[x + y * length] = 255;
            halftone[(length - 1 - x) + y * length] = 255;

            halftone[x + length * (length - 1 - y)] = 255;
            halftone[(length - 1 - x) + length * (length - 1 - y)] = 255;
        }
    }

    return halftone;
}


std::vector<int> CrossHV::get_tones_inverted() const
{
    int length = space_ * 2 + thickness_;
    std::vector<int> halftone(length * length, 255);

    for (int y = 0; y < space_; y++)
    {
        for (int x = 0;  x < space_; x++)
        {
            halftone[x + y * length] = 0;
            halftone[(length - 1 - x) + y * length] = 0;

            halftone[x + length * (length - 1 - y)] = 0;
            halftone[(length - 1 - x) + length * (length - 1 - y)] = 0;
        }
    }

    return halftone;
}
