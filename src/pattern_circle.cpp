#include "pattern_circle.hh"

// Midpoint circle algorithm
Mat Circle::get_pattern(Mat* src_image) const
{
    return src_image->clone();
}

Mat Circle::get_pattern_inverted(Mat* src_image) const
{
    return src_image->clone();
}

std::vector<int> Circle::get_tones() const
{
    int length = space_*2 + ray_*2;
    std::vector<int> halftone = {};
    for (int y = 0; y < length; y++)
    {
        for (int x = 0; x < length; x++)
        {
            halftone.push_back(255);
        }
    }

    int center = ray_ + space_;
    int x = ray_;
    int y = 0;
    int P = 0;

    halftone[(x + center) + (-y + center) * length] = 0;
    halftone[(y + center) + (x + center) * length] = 0;
    halftone[(-y + center) + (x + center) * length] = 0;

    while (x > y)
    {
        y++;
        if (P <= 0)
            P = P + 2*y + 1;

        else
        {
            x--;
            P = P + 2*y - 2*x + 1;
        }

        if (x < y)
            break;

        halftone[(x + center) + (y + center) * length] = 0;
        halftone[(-x + center) + (y + center) * length] = 0;
        halftone[(x + center) + (-y + center) * length] = 0;
        halftone[(-x + center) + (-y + center) * length] = 0;

        if (x != y)
        {
            halftone[(y + center) + (x + center) * length] = 0;
            halftone[(-y + center) + (x + center) * length] = 0;
            halftone[(y + center) + (-x + center) * length] = 0;
            halftone[(-y + center) + (-x + center) * length] = 0;
        }

    }

    return halftone;
}

std::vector<int> Circle::get_tones_inverted() const
{
    return {};
}
