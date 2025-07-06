#include "pattern_cross_diag.hh"

Mat CrossDiag::get_pattern(Mat* src_image) const
{
    Mat halftone = Mat::zeros(src_image->size(), src_image->type());

    std::vector<int> pattern = get_tones();
    int tones_length = space_ + thickness_ * 2;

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

Mat CrossDiag::get_pattern_inverted(Mat* src_image) const
{
    Mat halftone = Mat::zeros(src_image->size(), src_image->type());

    std::vector<int> pattern = get_tones_inverted();
    int tones_length = space_ + thickness_ * 2;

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

std::vector<int> CrossDiag::get_tones() const
{
    int length = space_ + thickness_ * 2;
    std::vector<int> halftone(length * length, 255);

    for (int y = 0; y < length; y++)
    {
        for (int t = -thickness_/2; t <= thickness_/2; ++t)
        {
            int x1 = y + t;
            int x2 = (length - 1 - y) + t;

            if (x1 >= 0 && x1 < length)
                halftone[x1 + y * length] = 0;

            if (x2 >= 0 && x2 < length)
                halftone[x2 + y * length] = 0;
        }
    }

    return halftone;
}

std::vector<int> CrossDiag::get_tones_inverted() const
{
    int length = space_ + thickness_ * 2;
    std::vector<int> halftone(length * length, 0);

    for (int y = 0; y < length; y++)
    {
        for (int t = -thickness_/2; t <= thickness_/2; ++t)
        {
            int x1 = y + t;
            int x2 = (length - 1 - y) + t;

            if (x1 >= 0 && x1 < length)
                halftone[x1 + y * length] = 255;

            if (x2 >= 0 && x2 < length)
                halftone[x2 + y * length] = 255;
        }
    }

    return halftone;
}
