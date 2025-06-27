#pragma once

#include "image.hh"

#include <vector>

class Square
{
public:
    Square(int density, int space)
        : density_(density)
        , space_(space)
    {}

    int get_density();
    int get_space();

    void set_density(int density);
    void set_space(int space);

    tifo::rgb24_image *get_tone(int width, int height);

private:
    std::vector<int> get_tones();

    int density_;
    int space_;
};