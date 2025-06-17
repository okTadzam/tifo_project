#pragma once

#include "pattern.hh"

class Square : public Pattern
{
    Square(int size, int space)
        : size_(size)
        , space_(space)
    {}

    tifo::rgb24_image *get_image(int width, int height) override;
};