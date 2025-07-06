#include "pattern_shape_circle.hh"

#include <iostream>
#include <cmath>

// Midpoint circle algorithm
Mat Circle::get_pattern(Mat* src_image) const
{
    Mat halftone = Mat::zeros(src_image->size(), src_image->type());

    std::vector<int> pattern = get_tones();
    int tones_length = ray_ * 2 + space_ * 2;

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

Mat Circle::get_pattern_inverted(Mat* src_image) const
{
    Mat halftone = Mat::zeros(src_image->size(), src_image->type());

    std::vector<int> pattern = get_tones_inverted();
    int tones_length = ray_ * 2 + space_ * 2;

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

std::vector<int> Circle::get_tones() const
{
    int length = ray_*2 + space_ * 2;
    std::vector<int> halftone(length*length, 255);

    int center = ray_ + space_ - 1;
    int x = ray_;
    int y = 0;
    int P = 1 - ray_;

    auto draw_horizontal_line = [&](int x_start, int x_end, int y) {

        for (int x = x_start; x <= x_end; x++)
            halftone[x + y * length] = 0;
    };

    while (x >= y)
    {
        draw_horizontal_line(center - x, center + x, center + y);
        draw_horizontal_line(center - x, center + x, center - y);
        draw_horizontal_line(center - y, center + y, center + x);
        draw_horizontal_line(center - y, center + y, center - x);

        y++;

        if (P <= 0)
            P += 2 * y + 1;
        else
        {
            x--;
            P += 2 * y - 2 * x + 1;
        }
    }

    return halftone;
}

std::vector<int> Circle::get_tones_inverted() const
{
    int length = ray_*2 + space_ * 2;
    std::vector<int> halftone(length*length, 0);

    int center = ray_ + space_ - 1;
    int x = ray_;
    int y = 0;
    int P = 1 - ray_;

    auto draw_horizontal_line = [&](int x_start, int x_end, int y) {

        for (int x = x_start; x <= x_end; x++)
            halftone[x + y * length] = 255;
    };

    while (x >= y)
    {
        draw_horizontal_line(center - x, center + x, center + y);
        draw_horizontal_line(center - x, center + x, center - y);
        draw_horizontal_line(center - y, center + y, center + x);
        draw_horizontal_line(center - y, center + y, center - x);

        y++;

        if (P <= 0)
            P += 2 * y + 1;
        else
        {
            x--;
            P += 2 * y - 2 * x + 1;
        }
    }

    return halftone;
}
