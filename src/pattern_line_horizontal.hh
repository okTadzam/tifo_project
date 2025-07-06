#pragma once

#include "pattern.hh"

class HorizontalLine : public Pattern
{
public:
    HorizontalLine(int thickness, int space)
            : thickness_(thickness)
            , space_(space)
    {}


    Mat get_pattern(Mat* src_image) const override;
    Mat get_pattern_inverted(Mat* src_image) const override;

    std::vector<int> get_tones() const override;
    std::vector<int> get_tones_inverted() const override;

public:
    int thickness_;
    int space_;
};
