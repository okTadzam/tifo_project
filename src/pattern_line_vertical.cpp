#include "pattern_line_vertical.hh"

Mat VerticalLine::get_pattern(Mat* src_image) const
{
    Mat halftone = Mat::zeros(src_image->size(), src_image->type());

    std::vector<int> pattern = get_tones();
    int tones_length = space_ + thickness_;

    for (int y = 0; y < src_image->rows; y++)
    {
        for (int x = 0; x < src_image->cols; x++)
        {
            int pattern_x = x % tones_length;
            int pattern_y = y % tones_length;
            if (x%(2*tones_length) > x%tones_length)
            {
                pattern_y += tones_length/2;
                pattern_y = pattern_y % tones_length;
            }
            halftone.data[src_image->cols * y + x] = pattern[tones_length * pattern_y + pattern_x];
        }
    }

    return halftone;
}

Mat VerticalLine::get_pattern_inverted(Mat* src_image) const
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
            if (x%(2*tones_length) > x%tones_length)
            {
                pattern_y += tones_length/2;
                pattern_y = pattern_y % tones_length;
            }
            halftone.data[src_image->cols * y + x] = pattern[tones_length * pattern_y + pattern_x];
        }
    }

    return halftone;
}

std::vector<int> VerticalLine::get_tones() const
{
    int length = space_ + thickness_;
    std::vector<int> halftone(length * length, 255);

    for (int y = 0; y < length; y++)
    {
        for (int x = space_; x < length; x++)
            halftone[x + y * length] = 0;
    }

    return halftone;
}

std::vector<int> VerticalLine::get_tones_inverted() const
{
    int length = space_ + thickness_;
    std::vector<int> halftone(length * length, 0);

    for (int y = 0; y < length; y++)
    {
        for (int x = space_; x < length; x++)
            halftone[x + y * length] = 255;
    }

    return halftone;
}
