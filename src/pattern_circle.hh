#pragma once

#include "pattern.hh"

//#include <vector>
//#include <opencv4/opencv2/opencv.hpp>
//
//using namespace cv;

class Circle : public Pattern
{
public:
    Circle(int ray, int space)
    : ray_(ray)
    , space_(space)
    {}


    // midpoint circle algorithm
    Mat get_pattern(Mat* src_image) const override;
    Mat get_pattern_inverted(Mat* src_image) const override;

    std::vector<int> get_tones() const override;
    std::vector<int> get_tones_inverted() const override;

public:
    int ray_;
    int space_;
};