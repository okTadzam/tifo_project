#pragma once

#include <vector>
#include <opencv4/opencv2/opencv.hpp>

using namespace cv;

class Pattern
{
public:
    virtual Mat get_pattern(Mat* src_image) const = 0;
    virtual Mat get_pattern_inverted(Mat* src_image) const = 0;

    virtual std::vector<int> get_tones() const = 0;
    virtual std::vector<int> get_tones_inverted() const = 0;

    virtual ~Pattern() = default;

};