#pragma once

#include "image.hh"

#include <vector>
#include <opencv4/opencv2/opencv.hpp>

using namespace cv;

class Square_old
{
public:
    Square_old(int density, int space)
        : density_(density)
        , space_(space)
    {}

    int get_density();
    int get_space();

    void set_density(int density);
    void set_space(int space);

    tifo::rgb24_image *get_tone(int width, int height);
    Mat get_pattern(Mat* rbg_image);
    Mat get_pattern_inverted(Mat* rbg_image);

private:
    std::vector<int> get_tones();
    std::vector<int> get_tones_inverted();

    int density_;
    int space_;
};