#pragma once

#include "image.hh"

class Pattern
{
public:
    Pattern(int size, int space)
        : size_(size)
        , space_(space)
    {}

    virtual tifo::rgb24_image *get_image(int width, int height) = 0;

public:
    int size_;
    int space_;
};