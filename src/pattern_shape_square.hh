#pragma once

#include "pattern.hh"

class Square : public Pattern
{
public:
    Square(int density, int space)
            : density_(density)
            , space_(space)
    {}


    // midpoint circle algorithm
    Mat get_pattern(Mat* src_image) const override;
    Mat get_pattern_inverted(Mat* src_image) const override;

    std::vector<int> get_tones() const override;
    std::vector<int> get_tones_inverted() const override;

public:
    int density_;
    int space_;
};
